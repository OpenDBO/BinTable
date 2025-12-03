/**
 * @file Table.cpp
 * @brief 表格数据容器实现
 */

#include "BinTable/Table.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <sstream>
#include <cstring>
#include <algorithm>
#include <codecvt>
#include <locale>

using json = nlohmann::json;
using ordered_json = nlohmann::ordered_json;

namespace BinTable {

    // 将非 UTF-8 字符串转换为安全的 UTF-8 字符串
    // 无效字节会被替换为 Unicode 替换字符或转义
    static std::string SanitizeToUtf8(const std::string& input) {
        std::string result;
        result.reserve(input.size());
        
        for (size_t i = 0; i < input.size(); ++i) {
            unsigned char c = static_cast<unsigned char>(input[i]);
            
            if (c < 0x80) {
                // ASCII 字符，直接保留
                result += static_cast<char>(c);
            }
            else if ((c & 0xE0) == 0xC0 && i + 1 < input.size()) {
                // 可能是 2 字节 UTF-8 序列
                unsigned char c2 = static_cast<unsigned char>(input[i + 1]);
                if ((c2 & 0xC0) == 0x80) {
                    result += static_cast<char>(c);
                    result += static_cast<char>(c2);
                    ++i;
                } else {
                    // 无效序列，用替换字符
                    result += "?";
                }
            }
            else if ((c & 0xF0) == 0xE0 && i + 2 < input.size()) {
                // 可能是 3 字节 UTF-8 序列
                unsigned char c2 = static_cast<unsigned char>(input[i + 1]);
                unsigned char c3 = static_cast<unsigned char>(input[i + 2]);
                if ((c2 & 0xC0) == 0x80 && (c3 & 0xC0) == 0x80) {
                    result += static_cast<char>(c);
                    result += static_cast<char>(c2);
                    result += static_cast<char>(c3);
                    i += 2;
                } else {
                    result += "?";
                }
            }
            else if ((c & 0xF8) == 0xF0 && i + 3 < input.size()) {
                // 可能是 4 字节 UTF-8 序列
                unsigned char c2 = static_cast<unsigned char>(input[i + 1]);
                unsigned char c3 = static_cast<unsigned char>(input[i + 2]);
                unsigned char c4 = static_cast<unsigned char>(input[i + 3]);
                if ((c2 & 0xC0) == 0x80 && (c3 & 0xC0) == 0x80 && (c4 & 0xC0) == 0x80) {
                    result += static_cast<char>(c);
                    result += static_cast<char>(c2);
                    result += static_cast<char>(c3);
                    result += static_cast<char>(c4);
                    i += 3;
                } else {
                    result += "?";
                }
            }
            else {
                // 无效字节，用 ? 替换
                result += "?";
            }
        }
        
        return result;
    }

    // ============================================================================
    // Record
    // ============================================================================

    Record::Record(const TableSchema* schema, uint8_t* data)
        : m_schema(schema)
        , m_data(data)
        , m_mutableData(data)
    {
    }

    Record::Record(const TableSchema* schema, const uint8_t* data)
        : m_schema(schema)
        , m_data(data)
        , m_mutableData(nullptr)
    {
    }

    const uint8_t* Record::GetFieldPtr(int32_t fieldIndex) const {
        const auto* field = m_schema->GetField(fieldIndex);
        if (!field) return nullptr;
        return m_data + field->offset;
    }

    uint8_t* Record::GetMutableFieldPtr(int32_t fieldIndex) {
        if (!m_mutableData) return nullptr;
        const auto* field = m_schema->GetField(fieldIndex);
        if (!field) return nullptr;
        return m_mutableData + field->offset;
    }

    std::string Record::GetValue(int32_t fieldIndex) const {
        const auto* field = m_schema->GetField(fieldIndex);
        if (!field) return "";

        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        if (!ptr) return "";

        switch (field->type) {
        case FieldType::Int8:
            return std::to_string(*reinterpret_cast<const int8_t*>(ptr));
        case FieldType::Int16:
            return std::to_string(*reinterpret_cast<const int16_t*>(ptr));
        case FieldType::Int32:
            return std::to_string(*reinterpret_cast<const int32_t*>(ptr));
        case FieldType::Int64:
            return std::to_string(*reinterpret_cast<const int64_t*>(ptr));
        case FieldType::UInt8:
            return std::to_string(*reinterpret_cast<const uint8_t*>(ptr));
        case FieldType::UInt16:
            return std::to_string(*reinterpret_cast<const uint16_t*>(ptr));
        case FieldType::UInt32:
            return std::to_string(*reinterpret_cast<const uint32_t*>(ptr));
        case FieldType::UInt64:
            return std::to_string(*reinterpret_cast<const uint64_t*>(ptr));
        case FieldType::Float: {
            std::ostringstream oss;
            oss << *reinterpret_cast<const float*>(ptr);
            return oss.str();
        }
        case FieldType::Double: {
            std::ostringstream oss;
            oss << *reinterpret_cast<const double*>(ptr);
            return oss.str();
        }
        case FieldType::Bool:
            return *ptr ? "true" : "false";
        case FieldType::String:
            return GetString(fieldIndex);
        case FieldType::WString: {
            std::wstring wstr = GetWString(fieldIndex);
            // 转换为 UTF-8
            try {
                std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
                return converter.to_bytes(wstr);
            }
            catch (...) {
                return "";
            }
        }
        case FieldType::Vector2: {
            const float* v = reinterpret_cast<const float*>(ptr);
            std::ostringstream oss;
            oss << v[0] << "," << v[1];
            return oss.str();
        }
        case FieldType::Vector3: {
            const float* v = reinterpret_cast<const float*>(ptr);
            std::ostringstream oss;
            oss << v[0] << "," << v[1] << "," << v[2];
            return oss.str();
        }
        case FieldType::Vector4: {
            const float* v = reinterpret_cast<const float*>(ptr);
            std::ostringstream oss;
            oss << v[0] << "," << v[1] << "," << v[2] << "," << v[3];
            return oss.str();
        }
        case FieldType::Bytes: {
            std::ostringstream oss;
            for (int32_t i = 0; i < field->size; ++i) {
                if (i > 0) oss << ",";
                oss << static_cast<int>(ptr[i]);
            }
            return oss.str();
        }
        case FieldType::Array:
            return GetArrayValue(fieldIndex);
        case FieldType::Array2D:
            return GetArray2DValue(fieldIndex);
        default:
            return "";
        }
    }

    std::string Record::GetArrayValue(int32_t fieldIndex) const {
        const auto* field = m_schema->GetField(fieldIndex);
        if (!field || field->type != FieldType::Array) return "";

        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        if (!ptr) return "";

        std::ostringstream oss;
        int32_t elementSize = field->GetElementSize();

        for (int32_t i = 0; i < field->arrayDim1; ++i) {
            if (i > 0) oss << ",";
            const uint8_t* elemPtr = ptr + i * elementSize;
            oss << GetElementValueString(elemPtr, field->elementType);
        }
        return oss.str();
    }

    std::string Record::GetArray2DValue(int32_t fieldIndex) const {
        const auto* field = m_schema->GetField(fieldIndex);
        if (!field || field->type != FieldType::Array2D) return "";

        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        if (!ptr) return "";

        std::ostringstream oss;
        int32_t elementSize = field->GetElementSize();

        for (int32_t i = 0; i < field->arrayDim1; ++i) {
            if (i > 0) oss << ";";
            for (int32_t j = 0; j < field->arrayDim2; ++j) {
                if (j > 0) oss << ",";
                const uint8_t* elemPtr = ptr + (i * field->arrayDim2 + j) * elementSize;
                oss << GetElementValueString(elemPtr, field->elementType);
            }
        }
        return oss.str();
    }

    std::string Record::GetElementValueString(const uint8_t* ptr, FieldType type) const {
        switch (type) {
        case FieldType::Int8:
            return std::to_string(*reinterpret_cast<const int8_t*>(ptr));
        case FieldType::Int16:
            return std::to_string(*reinterpret_cast<const int16_t*>(ptr));
        case FieldType::Int32:
            return std::to_string(*reinterpret_cast<const int32_t*>(ptr));
        case FieldType::Int64:
            return std::to_string(*reinterpret_cast<const int64_t*>(ptr));
        case FieldType::UInt8:
            return std::to_string(*reinterpret_cast<const uint8_t*>(ptr));
        case FieldType::UInt16:
            return std::to_string(*reinterpret_cast<const uint16_t*>(ptr));
        case FieldType::UInt32:
            return std::to_string(*reinterpret_cast<const uint32_t*>(ptr));
        case FieldType::UInt64:
            return std::to_string(*reinterpret_cast<const uint64_t*>(ptr));
        case FieldType::Float: {
            std::ostringstream oss;
            oss << *reinterpret_cast<const float*>(ptr);
            return oss.str();
        }
        case FieldType::Double: {
            std::ostringstream oss;
            oss << *reinterpret_cast<const double*>(ptr);
            return oss.str();
        }
        case FieldType::Bool:
            return *ptr ? "1" : "0";
        default:
            return "0";
        }
    }

    std::string Record::GetValue(const std::string& fieldName) const {
        int32_t index = m_schema->GetFieldIndex(fieldName);
        return GetValue(index);
    }

    bool Record::SetValue(int32_t fieldIndex, const std::string& value) {
        if (!m_mutableData) return false;

        const auto* field = m_schema->GetField(fieldIndex);
        if (!field) return false;

        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (!ptr) return false;

        try {
            switch (field->type) {
            case FieldType::Int8:
                *reinterpret_cast<int8_t*>(ptr) = static_cast<int8_t>(std::stoi(value));
                break;
            case FieldType::Int16:
                *reinterpret_cast<int16_t*>(ptr) = static_cast<int16_t>(std::stoi(value));
                break;
            case FieldType::Int32:
                *reinterpret_cast<int32_t*>(ptr) = std::stoi(value);
                break;
            case FieldType::Int64:
                *reinterpret_cast<int64_t*>(ptr) = std::stoll(value);
                break;
            case FieldType::UInt8:
                *reinterpret_cast<uint8_t*>(ptr) = static_cast<uint8_t>(std::stoul(value));
                break;
            case FieldType::UInt16:
                *reinterpret_cast<uint16_t*>(ptr) = static_cast<uint16_t>(std::stoul(value));
                break;
            case FieldType::UInt32:
                *reinterpret_cast<uint32_t*>(ptr) = static_cast<uint32_t>(std::stoul(value));
                break;
            case FieldType::UInt64:
                *reinterpret_cast<uint64_t*>(ptr) = std::stoull(value);
                break;
            case FieldType::Float:
                *reinterpret_cast<float*>(ptr) = std::stof(value);
                break;
            case FieldType::Double:
                *reinterpret_cast<double*>(ptr) = std::stod(value);
                break;
            case FieldType::Bool:
                *ptr = (value == "1" || value == "true" || value == "True") ? 1 : 0;
                break;
            case FieldType::String:
                SetString(fieldIndex, value);
                break;
            case FieldType::WString: {
                try {
                    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
                    std::wstring wstr = converter.from_bytes(value);
                    SetWString(fieldIndex, wstr);
                }
                catch (...) {
                    return false;
                }
                break;
            }
            case FieldType::Vector2:
            case FieldType::Vector3:
            case FieldType::Vector4: {
                std::istringstream iss(value);
                std::string component;
                float* v = reinterpret_cast<float*>(ptr);
                int count = 0;
                int maxCount = (field->type == FieldType::Vector2) ? 2 :
                    (field->type == FieldType::Vector3) ? 3 : 4;
                while (std::getline(iss, component, ',') && count < maxCount) {
                    v[count++] = std::stof(component);
                }
                break;
            }
            case FieldType::Bytes: {
                std::istringstream iss(value);
                std::string component;
                int32_t count = 0;
                while (std::getline(iss, component, ',') && count < field->size) {
                    try {
                        ptr[count++] = static_cast<uint8_t>(std::stoul(component, nullptr, 0));
                    }
                    catch (...) {
                        ptr[count++] = 0;
                    }
                }
                while (count < field->size) {
                    ptr[count++] = 0;
                }
                break;
            }
            case FieldType::Array:
                return SetArrayValue(fieldIndex, value);
            case FieldType::Array2D:
                return SetArray2DValue(fieldIndex, value);
            default:
                return false;
            }
            return true;
        }
        catch (...) {
            return false;
        }
    }

    bool Record::SetArrayValue(int32_t fieldIndex, const std::string& value) {
        if (!m_mutableData) return false;

        const auto* field = m_schema->GetField(fieldIndex);
        if (!field || field->type != FieldType::Array) return false;

        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (!ptr) return false;

        std::istringstream iss(value);
        std::string component;
        int32_t elementSize = field->GetElementSize();
        int32_t count = 0;

        while (std::getline(iss, component, ',') && count < field->arrayDim1) {
            uint8_t* elemPtr = ptr + count * elementSize;
            SetElementValue(elemPtr, field->elementType, component);
            ++count;
        }

        // 填充剩余元素为0
        while (count < field->arrayDim1) {
            uint8_t* elemPtr = ptr + count * elementSize;
            std::memset(elemPtr, 0, elementSize);
            ++count;
        }

        return true;
    }

    bool Record::SetArray2DValue(int32_t fieldIndex, const std::string& value) {
        if (!m_mutableData) return false;

        const auto* field = m_schema->GetField(fieldIndex);
        if (!field || field->type != FieldType::Array2D) return false;

        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (!ptr) return false;

        int32_t elementSize = field->GetElementSize();

        // 分解行 (用 ; 分隔)
        std::istringstream rowIss(value);
        std::string rowStr;
        int32_t rowIdx = 0;

        while (std::getline(rowIss, rowStr, ';') && rowIdx < field->arrayDim1) {
            // 分解列 (用 , 分隔)
            std::istringstream colIss(rowStr);
            std::string component;
            int32_t colIdx = 0;

            while (std::getline(colIss, component, ',') && colIdx < field->arrayDim2) {
                uint8_t* elemPtr = ptr + (rowIdx * field->arrayDim2 + colIdx) * elementSize;
                SetElementValue(elemPtr, field->elementType, component);
                ++colIdx;
            }

            // 填充剩余列为0
            while (colIdx < field->arrayDim2) {
                uint8_t* elemPtr = ptr + (rowIdx * field->arrayDim2 + colIdx) * elementSize;
                std::memset(elemPtr, 0, elementSize);
                ++colIdx;
            }

            ++rowIdx;
        }

        // 填充剩余行为0
        while (rowIdx < field->arrayDim1) {
            for (int32_t colIdx = 0; colIdx < field->arrayDim2; ++colIdx) {
                uint8_t* elemPtr = ptr + (rowIdx * field->arrayDim2 + colIdx) * elementSize;
                std::memset(elemPtr, 0, elementSize);
            }
            ++rowIdx;
        }

        return true;
    }

    void Record::SetElementValue(uint8_t* ptr, FieldType type, const std::string& value) {
        try {
            switch (type) {
            case FieldType::Int8:
                *reinterpret_cast<int8_t*>(ptr) = static_cast<int8_t>(std::stoi(value));
                break;
            case FieldType::Int16:
                *reinterpret_cast<int16_t*>(ptr) = static_cast<int16_t>(std::stoi(value));
                break;
            case FieldType::Int32:
                *reinterpret_cast<int32_t*>(ptr) = std::stoi(value);
                break;
            case FieldType::Int64:
                *reinterpret_cast<int64_t*>(ptr) = std::stoll(value);
                break;
            case FieldType::UInt8:
                *reinterpret_cast<uint8_t*>(ptr) = static_cast<uint8_t>(std::stoul(value));
                break;
            case FieldType::UInt16:
                *reinterpret_cast<uint16_t*>(ptr) = static_cast<uint16_t>(std::stoul(value));
                break;
            case FieldType::UInt32:
                *reinterpret_cast<uint32_t*>(ptr) = static_cast<uint32_t>(std::stoul(value));
                break;
            case FieldType::UInt64:
                *reinterpret_cast<uint64_t*>(ptr) = std::stoull(value);
                break;
            case FieldType::Float:
                *reinterpret_cast<float*>(ptr) = std::stof(value);
                break;
            case FieldType::Double:
                *reinterpret_cast<double*>(ptr) = std::stod(value);
                break;
            case FieldType::Bool:
                *ptr = (value == "1" || value == "true" || value == "True") ? 1 : 0;
                break;
            default:
                break;
            }
        } catch (...) {
            // 解析失败时保持原值
        }
    }

    bool Record::SetValue(const std::string& fieldName, const std::string& value) {
        int32_t index = m_schema->GetFieldIndex(fieldName);
        return SetValue(index, value);
    }

    // ======== 单个数组元素访问 ========

    std::string Record::GetArrayElement(int32_t fieldIndex, int32_t arrayIndex) const {
        const auto* field = m_schema->GetField(fieldIndex);
        if (!field || field->type != FieldType::Array) return "";
        if (arrayIndex < 0 || arrayIndex >= field->arrayDim1) return "";

        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        if (!ptr) return "";

        int32_t elementSize = field->GetElementSize();
        const uint8_t* elemPtr = ptr + arrayIndex * elementSize;
        return GetElementValueString(elemPtr, field->elementType);
    }

    bool Record::SetArrayElement(int32_t fieldIndex, int32_t arrayIndex, const std::string& value) {
        if (!m_mutableData) return false;

        const auto* field = m_schema->GetField(fieldIndex);
        if (!field || field->type != FieldType::Array) return false;
        if (arrayIndex < 0 || arrayIndex >= field->arrayDim1) return false;

        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (!ptr) return false;

        int32_t elementSize = field->GetElementSize();
        uint8_t* elemPtr = ptr + arrayIndex * elementSize;
        SetElementValue(elemPtr, field->elementType, value);
        return true;
    }

    std::string Record::GetArray2DElement(int32_t fieldIndex, int32_t row, int32_t col) const {
        const auto* field = m_schema->GetField(fieldIndex);
        if (!field || field->type != FieldType::Array2D) return "";
        if (row < 0 || row >= field->arrayDim1) return "";
        if (col < 0 || col >= field->arrayDim2) return "";

        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        if (!ptr) return "";

        int32_t elementSize = field->GetElementSize();
        const uint8_t* elemPtr = ptr + (row * field->arrayDim2 + col) * elementSize;
        return GetElementValueString(elemPtr, field->elementType);
    }

    bool Record::SetArray2DElement(int32_t fieldIndex, int32_t row, int32_t col, const std::string& value) {
        if (!m_mutableData) return false;

        const auto* field = m_schema->GetField(fieldIndex);
        if (!field || field->type != FieldType::Array2D) return false;
        if (row < 0 || row >= field->arrayDim1) return false;
        if (col < 0 || col >= field->arrayDim2) return false;

        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (!ptr) return false;

        int32_t elementSize = field->GetElementSize();
        uint8_t* elemPtr = ptr + (row * field->arrayDim2 + col) * elementSize;
        SetElementValue(elemPtr, field->elementType, value);
        return true;
    }

    std::string Record::GetArray2DRow(int32_t fieldIndex, int32_t row) const {
        const auto* field = m_schema->GetField(fieldIndex);
        if (!field || field->type != FieldType::Array2D) return "";
        if (row < 0 || row >= field->arrayDim1) return "";

        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        if (!ptr) return "";

        std::ostringstream oss;
        int32_t elementSize = field->GetElementSize();

        for (int32_t col = 0; col < field->arrayDim2; ++col) {
            if (col > 0) oss << ",";
            const uint8_t* elemPtr = ptr + (row * field->arrayDim2 + col) * elementSize;
            oss << GetElementValueString(elemPtr, field->elementType);
        }
        return oss.str();
    }

    bool Record::SetArray2DRow(int32_t fieldIndex, int32_t row, const std::string& value) {
        if (!m_mutableData) return false;

        const auto* field = m_schema->GetField(fieldIndex);
        if (!field || field->type != FieldType::Array2D) return false;
        if (row < 0 || row >= field->arrayDim1) return false;

        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (!ptr) return false;

        int32_t elementSize = field->GetElementSize();

        std::istringstream iss(value);
        std::string component;
        int32_t col = 0;

        while (std::getline(iss, component, ',') && col < field->arrayDim2) {
            uint8_t* elemPtr = ptr + (row * field->arrayDim2 + col) * elementSize;
            SetElementValue(elemPtr, field->elementType, component);
            ++col;
        }

        // 填充剩余列为0
        while (col < field->arrayDim2) {
            uint8_t* elemPtr = ptr + (row * field->arrayDim2 + col) * elementSize;
            std::memset(elemPtr, 0, elementSize);
            ++col;
        }

        return true;
    }

    int32_t Record::GetInt32(int32_t fieldIndex) const {
        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        return ptr ? *reinterpret_cast<const int32_t*>(ptr) : 0;
    }

    uint32_t Record::GetUInt32(int32_t fieldIndex) const {
        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        return ptr ? *reinterpret_cast<const uint32_t*>(ptr) : 0;
    }

    int64_t Record::GetInt64(int32_t fieldIndex) const {
        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        return ptr ? *reinterpret_cast<const int64_t*>(ptr) : 0;
    }

    uint64_t Record::GetUInt64(int32_t fieldIndex) const {
        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        return ptr ? *reinterpret_cast<const uint64_t*>(ptr) : 0;
    }

    float Record::GetFloat(int32_t fieldIndex) const {
        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        return ptr ? *reinterpret_cast<const float*>(ptr) : 0.0f;
    }

    double Record::GetDouble(int32_t fieldIndex) const {
        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        return ptr ? *reinterpret_cast<const double*>(ptr) : 0.0;
    }

    bool Record::GetBool(int32_t fieldIndex) const {
        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        return ptr ? (*ptr != 0) : false;
    }

    std::string Record::GetString(int32_t fieldIndex) const {
        const auto* field = m_schema->GetField(fieldIndex);
        if (!field) return "";

        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        if (!ptr) return "";

        // 找到字符串结束位置
        int32_t maxLen = field->size;
        int32_t len = 0;
        while (len < maxLen && ptr[len] != '\0') {
            ++len;
        }

        return std::string(reinterpret_cast<const char*>(ptr), len);
    }

    std::wstring Record::GetWString(int32_t fieldIndex) const {
        const auto* field = m_schema->GetField(fieldIndex);
        if (!field) return L"";

        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        if (!ptr) return L"";

        const wchar_t* wptr = reinterpret_cast<const wchar_t*>(ptr);
        int32_t maxLen = field->size / sizeof(wchar_t);
        int32_t len = 0;
        while (len < maxLen && wptr[len] != L'\0') {
            ++len;
        }

        return std::wstring(wptr, len);
    }

    void Record::SetInt32(int32_t fieldIndex, int32_t value) {
        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (ptr) {
            *reinterpret_cast<int32_t*>(ptr) = value;
        }
    }

    void Record::SetUInt32(int32_t fieldIndex, uint32_t value) {
        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (ptr) {
            *reinterpret_cast<uint32_t*>(ptr) = value;
        }
    }

    void Record::SetFloat(int32_t fieldIndex, float value) {
        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (ptr) {
            *reinterpret_cast<float*>(ptr) = value;
        }
    }

    void Record::SetBool(int32_t fieldIndex, bool value) {
        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (ptr) {
            *ptr = value ? 1 : 0;
        }
    }

    void Record::SetString(int32_t fieldIndex, const std::string& value) {
        const auto* field = m_schema->GetField(fieldIndex);
        if (!field) return;

        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (!ptr) return;

        std::memset(ptr, 0, field->size);
        size_t copyLen = std::min(static_cast<size_t>(field->size - 1), value.size());
        std::memcpy(ptr, value.c_str(), copyLen);
    }

    void Record::SetWString(int32_t fieldIndex, const std::wstring& value) {
        const auto* field = m_schema->GetField(fieldIndex);
        if (!field) return;

        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (!ptr) return;

        std::memset(ptr, 0, field->size);
        int32_t maxLen = field->size / sizeof(wchar_t) - 1;
        size_t copyLen = std::min(static_cast<size_t>(maxLen), value.size());
        std::memcpy(ptr, value.c_str(), copyLen * sizeof(wchar_t));
    }

    void Record::GetVector3(int32_t fieldIndex, float* x, float* y, float* z) const {
        const uint8_t* ptr = GetFieldPtr(fieldIndex);
        if (ptr) {
            const float* v = reinterpret_cast<const float*>(ptr);
            if (x) *x = v[0];
            if (y) *y = v[1];
            if (z) *z = v[2];
        }
    }

    void Record::SetVector3(int32_t fieldIndex, float x, float y, float z) {
        uint8_t* ptr = GetMutableFieldPtr(fieldIndex);
        if (ptr) {
            float* v = reinterpret_cast<float*>(ptr);
            v[0] = x;
            v[1] = y;
            v[2] = z;
        }
    }

    std::string Record::ToJson() const {
        ordered_json j;

        for (int32_t i = 0; i < m_schema->GetFieldCount(); ++i) {
            const auto* field = m_schema->GetField(i);
            if (!field) continue;

            std::string value = GetValue(i);

            // 根据类型决定 JSON 值类型
            switch (field->type) {
            case FieldType::Int8:
            case FieldType::Int16:
            case FieldType::Int32:
            case FieldType::Int64:
            case FieldType::UInt8:
            case FieldType::UInt16:
            case FieldType::UInt32:
            case FieldType::UInt64:
                try {
                    j[field->name] = std::stoll(value);
                }
                catch (...) {
                    j[field->name] = 0;
                }
                break;
            case FieldType::Float:
            case FieldType::Double:
                try {
                    j[field->name] = std::stod(value);
                }
                catch (...) {
                    j[field->name] = 0.0;
                }
                break;
            case FieldType::Bool:
                j[field->name] = (value == "true");
                break;
            default:
                // 清理非 UTF-8 字符，避免 JSON 序列化错误
                j[field->name] = SanitizeToUtf8(value);
                break;
            }
        }

        return j.dump();
    }

    // ============================================================================
    // Table
    // ============================================================================

    Table::Table()
        : m_modified(false)
    {
    }

    Table::~Table() = default;

    void Table::SetSchema(std::shared_ptr<TableSchema> schema) {
        m_schema = schema;
        Clear();
    }

    bool Table::LoadFromFile(const std::string& filePath) {
        if (!m_schema) {
            m_lastError = "Schema not set";
            return false;
        }

        std::ifstream file(filePath, std::ios::binary);
        if (!file.is_open()) {
            m_lastError = "Cannot open file: " + filePath;
            return false;
        }

        // 获取文件大小
        file.seekg(0, std::ios::end);
        size_t fileSize = static_cast<size_t>(file.tellg());
        file.seekg(0, std::ios::beg);

        int32_t skipBytes = m_schema->GetSkipBytes();
        int32_t recordSize = m_schema->GetRecordSize();

        if (recordSize <= 0) {
            m_lastError = "Invalid record size";
            return false;
        }

        // 读取文件头
        m_headerData.clear();
        if (skipBytes > 0) {
            if (fileSize < static_cast<size_t>(skipBytes)) {
                m_lastError = "File too small";
                return false;
            }
            m_headerData.resize(skipBytes);
            file.read(reinterpret_cast<char*>(m_headerData.data()), skipBytes);
        }

        // 自动计算记录数量 (读取到文件结尾)
        size_t dataSize = fileSize - skipBytes;
        uint32_t recordCount = static_cast<uint32_t>(dataSize / recordSize);

        // 读取记录
        m_records.clear();
        m_records.reserve(recordCount);

        for (uint32_t i = 0; i < recordCount; ++i) {
            std::vector<uint8_t> record(recordSize);
            file.read(reinterpret_cast<char*>(record.data()), recordSize);

            if (file.gcount() != recordSize) {
                break;
            }

            m_records.push_back(std::move(record));
        }

        m_modified = false;
        return true;
    }

    bool Table::SaveToFile(const std::string& filePath) const {
        if (!m_schema) {
            return false;
        }

        std::ofstream file(filePath, std::ios::binary);
        if (!file.is_open()) {
            return false;
        }

        // 写入文件头
        if (!m_headerData.empty()) {
            file.write(reinterpret_cast<const char*>(m_headerData.data()), m_headerData.size());
        }
        else {
            // 写入跳过的字节 (填充0)
            int32_t skipBytes = m_schema->GetSkipBytes();
            for (int32_t i = 0; i < skipBytes; ++i) {
                file.put(0);
            }
        }

        // 写入记录
        for (const auto& record : m_records) {
            file.write(reinterpret_cast<const char*>(record.data()), record.size());
        }

        return true;
    }

    bool Table::LoadFromMemory(const uint8_t* data, size_t size) {
        if (!m_schema || !data) {
            return false;
        }

        int32_t skipBytes = m_schema->GetSkipBytes();
        int32_t recordSize = m_schema->GetRecordSize();

        if (recordSize <= 0 || size < static_cast<size_t>(skipBytes)) {
            return false;
        }

        // 读取文件头
        m_headerData.clear();
        if (skipBytes > 0) {
            m_headerData.assign(data, data + skipBytes);
        }

        // 自动计算记录数量
        size_t dataSize = size - skipBytes;
        uint32_t recordCount = static_cast<uint32_t>(dataSize / recordSize);

        // 读取记录
        m_records.clear();
        m_records.reserve(recordCount);

        const uint8_t* ptr = data + skipBytes;
        for (uint32_t i = 0; i < recordCount; ++i) {
            m_records.emplace_back(ptr, ptr + recordSize);
            ptr += recordSize;
        }

        m_modified = false;
        return true;
    }

    Record Table::GetRecord(int32_t index) {
        if (index < 0 || index >= static_cast<int32_t>(m_records.size())) {
            return Record(m_schema.get(), static_cast<uint8_t*>(nullptr));
        }
        return Record(m_schema.get(), m_records[index].data());
    }

    Record Table::GetRecord(int32_t index) const {
        if (index < 0 || index >= static_cast<int32_t>(m_records.size())) {
            return Record(m_schema.get(), static_cast<const uint8_t*>(nullptr));
        }
        return Record(m_schema.get(), m_records[index].data());
    }

    int32_t Table::AddRecord() {
        if (!m_schema) return -1;

        int32_t recordSize = m_schema->GetRecordSize();
        m_records.emplace_back(recordSize, 0);
        m_modified = true;

        return static_cast<int32_t>(m_records.size()) - 1;
    }

    bool Table::DeleteRecord(int32_t index) {
        if (index < 0 || index >= static_cast<int32_t>(m_records.size())) {
            return false;
        }

        m_records.erase(m_records.begin() + index);
        m_modified = true;
        return true;
    }

    int32_t Table::DuplicateRecord(int32_t index) {
        if (index < 0 || index >= static_cast<int32_t>(m_records.size())) {
            return -1;
        }

        m_records.push_back(m_records[index]);
        m_modified = true;

        return static_cast<int32_t>(m_records.size()) - 1;
    }

    void Table::Clear() {
        m_records.clear();
        m_modified = false;
    }

    std::string Table::GetFieldValue(int32_t recordIndex, int32_t fieldIndex) const {
        Record record = GetRecord(recordIndex);
        return record.GetValue(fieldIndex);
    }

    bool Table::SetFieldValue(int32_t recordIndex, int32_t fieldIndex, const std::string& value) {
        if (recordIndex < 0 || recordIndex >= static_cast<int32_t>(m_records.size())) {
            return false;
        }

        Record record = GetRecord(recordIndex);
        if (record.SetValue(fieldIndex, value)) {
            m_modified = true;
            return true;
        }
        return false;
    }

    std::vector<int32_t> Table::Search(const std::string& keyword, int32_t fieldIndex) const {
        std::vector<int32_t> results;

        if (!m_schema || keyword.empty()) {
            return results;
        }

        std::string lowerKeyword = keyword;
        std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(), ::tolower);

        int32_t fieldCount = m_schema->GetFieldCount();

        for (int32_t i = 0; i < static_cast<int32_t>(m_records.size()); ++i) {
            Record record = GetRecord(i);

            int32_t startField = (fieldIndex >= 0) ? fieldIndex : 0;
            int32_t endField = (fieldIndex >= 0) ? fieldIndex + 1 : fieldCount;

            for (int32_t f = startField; f < endField; ++f) {
                std::string value = record.GetValue(f);
                std::transform(value.begin(), value.end(), value.begin(), ::tolower);

                if (value.find(lowerKeyword) != std::string::npos) {
                    results.push_back(i);
                    break;
                }
            }
        }

        return results;
    }

    std::string Table::ToJson() const {
        json j;
        j["schema"] = m_schema ? m_schema->GetName() : "";
        j["recordCount"] = m_records.size();

        json recordsJson = json::array();
        for (int32_t i = 0; i < static_cast<int32_t>(m_records.size()); ++i) {
            Record record = GetRecord(i);
            recordsJson.push_back(json::parse(record.ToJson()));
        }
        j["records"] = recordsJson;

        return j.dump(2);
    }

    bool Table::ExportToCsv(const std::string& filePath) const {
        if (!m_schema) return false;

        std::ofstream file(filePath);
        if (!file.is_open()) return false;

        // 写入表头
        for (int32_t i = 0; i < m_schema->GetFieldCount(); ++i) {
            const auto* field = m_schema->GetField(i);
            if (i > 0) file << ",";
            file << field->name;
        }
        file << "\n";

        // 写入数据
        for (int32_t r = 0; r < static_cast<int32_t>(m_records.size()); ++r) {
            Record record = GetRecord(r);
            for (int32_t f = 0; f < m_schema->GetFieldCount(); ++f) {
                if (f > 0) file << ",";
                std::string value = record.GetValue(f);

                // CSV 转义
                if (value.find(',') != std::string::npos ||
                    value.find('"') != std::string::npos ||
                    value.find('\n') != std::string::npos) {
                    file << "\"";
                    for (char c : value) {
                        if (c == '"') file << "\"\"";
                        else file << c;
                    }
                    file << "\"";
                }
                else {
                    file << value;
                }
            }
            file << "\n";
        }

        return true;
    }

    void Table::UpdateHeaderSize(int32_t newSize) {
        if (newSize < 0) newSize = 0;
        m_headerData.resize(newSize, 0);
    }

} // namespace BinTable
