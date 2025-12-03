/**
 * @file Schema.cpp
 * @brief Schema 实现
 */

#include "BinTable/Schema.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <filesystem>

using json = nlohmann::json;
namespace fs = std::filesystem;

namespace BinTable {

// ============================================================================
// TableSchema
// ============================================================================

TableSchema::TableSchema()
    : m_alignment(4)
    , m_recordSize(0)
    , m_skipBytes(0)
    , m_forceAlignment(false)
{
}

TableSchema::~TableSchema() = default;

bool TableSchema::LoadFromJson(const std::string& jsonStr) {
    try {
        json j = json::parse(jsonStr);

        // 基本信息
        m_name = j.value("name", "");
        m_displayName = j.value("displayName", m_name);
        m_description = j.value("description", "");
        m_binaryFile = j.value("binaryFile", "");
        m_alignment = j.value("alignment", 4);
        m_skipBytes = j.value("skipBytes", 0);
        m_forceAlignment = j.value("forceAlignment", false);

        if (m_name.empty()) {
            m_lastError = "Schema name is required";
            return false;
        }

        // 解析字段
        m_fields.clear();
        m_fieldIndex.clear();

        if (!j.contains("fields") || !j["fields"].is_array()) {
            m_lastError = "Fields array is required";
            return false;
        }

        for (const auto& fieldJson : j["fields"]) {
            FieldDescriptor field;

            field.name = fieldJson.value("name", "");
            if (field.name.empty()) {
                m_lastError = "Field name is required";
                return false;
            }

            field.displayName = fieldJson.value("displayName", field.name);
            field.description = fieldJson.value("description", "");

            // 解析类型
            std::string typeStr = fieldJson.value("type", "");
            field.type = ParseFieldType(typeStr);
            if (field.type == FieldType::Unknown) {
                m_lastError = "Unknown field type: " + typeStr;
                return false;
            }

            // 大小和数组长度
            int32_t defaultSize = GetDefaultTypeSize(field.type);
            field.size = fieldJson.value("size", defaultSize);
            field.arrayLength = fieldJson.value("length", 0);

            // 对于字符串类型，size 通常是字符数量
            if (field.type == FieldType::String && field.arrayLength == 0) {
                field.arrayLength = field.size;
                // size 保持为字节数
            } else if (field.type == FieldType::WString && field.arrayLength == 0) {
                field.arrayLength = field.size;
                field.size = field.arrayLength * 2;  // wchar_t = 2 bytes
            }

            // 解析数组类型
            if (field.type == FieldType::Array || field.type == FieldType::Array2D) {
                // 解析元素类型
                std::string elementTypeStr = fieldJson.value("elementType", "");
                field.elementType = ParseFieldType(elementTypeStr);
                if (field.elementType == FieldType::Unknown) {
                    m_lastError = "Unknown element type for array field: " + field.name;
                    return false;
                }

                // 解析维度
                field.arrayDim1 = fieldJson.value("dim1", fieldJson.value("arrayDim1", 0));
                field.arrayDim2 = fieldJson.value("dim2", fieldJson.value("arrayDim2", 0));

                // 也支持 "count" 作为一维数组的维度
                if (field.arrayDim1 == 0) {
                    field.arrayDim1 = fieldJson.value("count", 0);
                }

                if (field.arrayDim1 <= 0) {
                    m_lastError = "Invalid array dimension for field: " + field.name;
                    return false;
                }

                if (field.type == FieldType::Array2D && field.arrayDim2 <= 0) {
                    m_lastError = "Invalid second dimension for 2D array field: " + field.name;
                    return false;
                }

                // 解析显示模式
                std::string displayModeStr = fieldJson.value("displayMode", "expanded");
                field.displayMode = ParseArrayDisplayMode(displayModeStr);

                // 计算数组总大小
                int32_t elementSize = GetDefaultTypeSize(field.elementType);
                if (field.type == FieldType::Array) {
                    field.size = elementSize * field.arrayDim1;
                } else { // Array2D
                    field.size = elementSize * field.arrayDim1 * field.arrayDim2;
                }
            }

            field.isKey = fieldJson.value("key", false);
            field.isReadOnly = fieldJson.value("readOnly", false);
            field.defaultValue = fieldJson.value("default", "");

            // 记录字段索引
            m_fieldIndex[field.name] = static_cast<int32_t>(m_fields.size());
            m_fields.push_back(std::move(field));
        }

        // 计算布局
        CalculateLayout();

        return true;

    } catch (const json::exception& e) {
        m_lastError = std::string("JSON parse error: ") + e.what();
        return false;
    }
}

bool TableSchema::LoadFromFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        m_lastError = "Cannot open file: " + filePath;
        return false;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    return LoadFromJson(buffer.str());
}

std::string TableSchema::ToJson() const {
    json j;

    j["name"] = m_name;
    j["displayName"] = m_displayName;
    j["description"] = m_description;
    j["binaryFile"] = m_binaryFile;
    j["alignment"] = m_alignment;
    j["forceAlignment"] = m_forceAlignment;
    j["recordSize"] = m_recordSize;
    j["skipBytes"] = m_skipBytes;

    json fieldsJson = json::array();
    for (const auto& field : m_fields) {
        json fieldJson;
        fieldJson["name"] = field.name;
        fieldJson["displayName"] = field.displayName;
        fieldJson["description"] = field.description;
        fieldJson["type"] = GetFieldTypeName(field.type);
        fieldJson["offset"] = field.offset;
        fieldJson["size"] = field.size;
        fieldJson["arrayLength"] = field.arrayLength;

        // 数组类型额外字段
        if (field.type == FieldType::Array || field.type == FieldType::Array2D) {
            fieldJson["elementType"] = GetFieldTypeName(field.elementType);
            fieldJson["dim1"] = field.arrayDim1;
            if (field.type == FieldType::Array2D) {
                fieldJson["dim2"] = field.arrayDim2;
            }
            fieldJson["displayMode"] = GetArrayDisplayModeName(field.displayMode);
        }

        fieldJson["key"] = field.isKey;
        fieldJson["readOnly"] = field.isReadOnly;
        if (!field.defaultValue.empty()) {
            fieldJson["default"] = field.defaultValue;
        }
        fieldsJson.push_back(fieldJson);
    }
    j["fields"] = fieldsJson;

    // 使用 ensure_ascii=false 保留 UTF-8 字符，避免转义问题
    return j.dump(2, ' ', false, json::error_handler_t::replace);
}

const FieldDescriptor* TableSchema::GetField(int32_t index) const {
    if (index < 0 || index >= static_cast<int32_t>(m_fields.size())) {
        return nullptr;
    }
    return &m_fields[index];
}

const FieldDescriptor* TableSchema::GetFieldByName(const std::string& name) const {
    auto it = m_fieldIndex.find(name);
    if (it == m_fieldIndex.end()) {
        return nullptr;
    }
    return &m_fields[it->second];
}

int32_t TableSchema::GetFieldIndex(const std::string& name) const {
    auto it = m_fieldIndex.find(name);
    if (it == m_fieldIndex.end()) {
        return -1;
    }
    return it->second;
}

void TableSchema::CalculateLayout() {
    int32_t offset = 0;

    for (auto& field : m_fields) {
        int32_t effectiveAlignment;
        
        if (m_forceAlignment) {
            // 强制对齐模式：所有字段都对齐到结构体对齐值
            effectiveAlignment = m_alignment;
        } else {
            // 标准对齐模式：使用字段自然对齐和结构体对齐的较小值
            int32_t fieldAlignment;
            
            // 数组类型使用元素类型的对齐值
            if (field.IsArrayType() && field.elementType != FieldType::Unknown) {
                fieldAlignment = GetTypeAlignment(field.elementType);
            } else {
                fieldAlignment = GetTypeAlignment(field.type);
            }
            
            effectiveAlignment = std::min(fieldAlignment, m_alignment);
        }

        // 对齐当前偏移
        offset = AlignOffset(offset, effectiveAlignment);

        field.offset = offset;
        offset += field.size;
    }

    // 最终大小对齐到结构体对齐
    m_recordSize = AlignOffset(offset, m_alignment);
}

int32_t TableSchema::AlignOffset(int32_t offset, int32_t alignment) const {
    if (alignment <= 1) return offset;
    int32_t remainder = offset % alignment;
    if (remainder == 0) return offset;
    return offset + (alignment - remainder);
}

// ============================================================================
// SchemaRegistry
// ============================================================================

SchemaRegistry& SchemaRegistry::Instance() {
    static SchemaRegistry instance;
    return instance;
}

int32_t SchemaRegistry::LoadFromDirectory(const std::string& directory) {
    int32_t count = 0;

    try {
        for (const auto& entry : fs::directory_iterator(directory)) {
            if (entry.is_regular_file()) {
                std::string ext = entry.path().extension().string();
                std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

                if (ext == ".json") {
                    if (LoadSchema(entry.path().string())) {
                        ++count;
                    }
                }
            }
        }
    } catch (const fs::filesystem_error&) {
        // 目录不存在或无法访问
    }

    return count;
}

bool SchemaRegistry::LoadSchema(const std::string& filePath) {
    auto schema = std::make_shared<TableSchema>();
    if (!schema->LoadFromFile(filePath)) {
        return false;
    }
    return RegisterSchema(schema);
}

bool SchemaRegistry::RegisterSchema(std::shared_ptr<TableSchema> schema) {
    if (!schema || schema->GetName().empty()) {
        return false;
    }
    m_schemas[schema->GetName()] = schema;
    return true;
}

std::shared_ptr<TableSchema> SchemaRegistry::GetSchema(const std::string& name) const {
    auto it = m_schemas.find(name);
    if (it == m_schemas.end()) {
        return nullptr;
    }
    return it->second;
}

std::vector<std::string> SchemaRegistry::GetSchemaNames() const {
    std::vector<std::string> names;
    names.reserve(m_schemas.size());
    for (const auto& pair : m_schemas) {
        names.push_back(pair.first);
    }
    std::sort(names.begin(), names.end());
    return names;
}

void SchemaRegistry::Clear() {
    m_schemas.clear();
}

} // namespace BinTable
