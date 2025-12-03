/**
 * @file Types.h
 * @brief BinTable 核心类型定义
 */

#pragma once

#include <cstdint>
#include <string>

namespace BinTable {

/**
 * @brief 字段类型枚举 - 对应游戏表格的原生类型
 */
enum class FieldType : int32_t {
    Unknown = 0,

    // 整数类型
    Int8 = 1,
    Int16 = 2,
    Int32 = 3,
    Int64 = 4,
    UInt8 = 5,
    UInt16 = 6,
    UInt32 = 7,
    UInt64 = 8,

    // 浮点类型
    Float = 9,
    Double = 10,

    // 布尔
    Bool = 11,

    // 字符串
    String = 12,      // char[] - ANSI
    WString = 13,     // wchar_t[] - Unicode

    // 向量类型 (游戏常用)
    Vector2 = 14,     // float[2]
    Vector3 = 15,     // float[3]
    Vector4 = 16,     // float[4]

    // 原始字节
    Bytes = 17,

    // 数组类型
    Array = 18,       // 一维数组
    Array2D = 19,     // 二维数组
};

/**
 * @brief 数组显示模式
 */
enum class ArrayDisplayMode : int32_t {
    Expanded = 0,     // 展开显示: test[0]:0, test[1]:0, test[2]:0
    Compact = 1,      // 紧凑显示: test[3]: "0,0,0"
    RowExpanded = 2,  // 按行展开(二维数组): test[0][x]:"x,x,x", test[1][x]:"x,x,x"
};

/**
 * @brief 错误码
 */
enum class ErrorCode : int32_t {
    Success = 0,
    FileNotFound = 1,
    InvalidSchema = 2,
    InvalidFormat = 3,
    InvalidIndex = 4,
    InvalidField = 5,
    TypeMismatch = 6,
    OutOfRange = 7,
    IOError = 8,
    NotInitialized = 9,
    AlreadyExists = 10,
    InternalError = 99,
};

/**
 * @brief 获取类型名称
 */
inline const char* GetFieldTypeName(FieldType type) {
    switch (type) {
        case FieldType::Int8: return "int8";
        case FieldType::Int16: return "int16";
        case FieldType::Int32: return "int32";
        case FieldType::Int64: return "int64";
        case FieldType::UInt8: return "uint8";
        case FieldType::UInt16: return "uint16";
        case FieldType::UInt32: return "uint32";
        case FieldType::UInt64: return "uint64";
        case FieldType::Float: return "float";
        case FieldType::Double: return "double";
        case FieldType::Bool: return "bool";
        case FieldType::String: return "string";
        case FieldType::WString: return "wstring";
        case FieldType::Vector2: return "vector2";
        case FieldType::Vector3: return "vector3";
        case FieldType::Vector4: return "vector4";
        case FieldType::Bytes: return "bytes";
        case FieldType::Array: return "array";
        case FieldType::Array2D: return "array2d";
        default: return "unknown";
    }
}

/**
 * @brief 从字符串解析类型
 */
inline FieldType ParseFieldType(const std::string& str) {
    if (str == "int8" || str == "char" || str == "byte") return FieldType::Int8;
    if (str == "int16" || str == "short") return FieldType::Int16;
    if (str == "int32" || str == "int" || str == "long") return FieldType::Int32;
    if (str == "int64" || str == "longlong") return FieldType::Int64;
    if (str == "uint8" || str == "uchar" || str == "ubyte" || str == "BYTE") return FieldType::UInt8;
    if (str == "uint16" || str == "ushort" || str == "WORD") return FieldType::UInt16;
    if (str == "uint32" || str == "uint" || str == "ulong" || str == "DWORD" || str == "TBLIDX") return FieldType::UInt32;
    if (str == "uint64" || str == "ulonglong" || str == "QWORD") return FieldType::UInt64;
    if (str == "float" || str == "single") return FieldType::Float;
    if (str == "double") return FieldType::Double;
    if (str == "bool" || str == "boolean") return FieldType::Bool;
    if (str == "string" || str == "str" || str == "ansi") return FieldType::String;
    if (str == "wstring" || str == "wstr" || str == "unicode" || str == "WCHAR") return FieldType::WString;
    if (str == "vector2" || str == "vec2" || str == "float2") return FieldType::Vector2;
    if (str == "vector3" || str == "vec3" || str == "float3" || str == "CNtlVector") return FieldType::Vector3;
    if (str == "vector4" || str == "vec4" || str == "float4") return FieldType::Vector4;
    if (str == "bytes" || str == "binary" || str == "blob") return FieldType::Bytes;
    if (str == "array" || str == "array1d") return FieldType::Array;
    if (str == "array2d") return FieldType::Array2D;
    return FieldType::Unknown;
}

/**
 * @brief 从字符串解析数组显示模式
 */
inline ArrayDisplayMode ParseArrayDisplayMode(const std::string& str) {
    if (str == "compact") return ArrayDisplayMode::Compact;
    if (str == "row" || str == "rowExpanded") return ArrayDisplayMode::RowExpanded;
    return ArrayDisplayMode::Expanded;
}

/**
 * @brief 获取数组显示模式名称
 */
inline const char* GetArrayDisplayModeName(ArrayDisplayMode mode) {
    switch (mode) {
        case ArrayDisplayMode::Expanded: return "expanded";
        case ArrayDisplayMode::Compact: return "compact";
        case ArrayDisplayMode::RowExpanded: return "rowExpanded";
        default: return "expanded";
    }
}

/**
 * @brief 获取类型的默认大小
 */
inline int32_t GetDefaultTypeSize(FieldType type) {
    switch (type) {
        case FieldType::Int8:
        case FieldType::UInt8:
        case FieldType::Bool:
            return 1;
        case FieldType::Int16:
        case FieldType::UInt16:
            return 2;
        case FieldType::Int32:
        case FieldType::UInt32:
        case FieldType::Float:
            return 4;
        case FieldType::Int64:
        case FieldType::UInt64:
        case FieldType::Double:
            return 8;
        case FieldType::Vector2:
            return 8;   // 2 * sizeof(float)
        case FieldType::Vector3:
            return 12;  // 3 * sizeof(float)
        case FieldType::Vector4:
            return 16;  // 4 * sizeof(float)
        default:
            return 0;   // 需要显式指定
    }
}

/**
 * @brief 获取类型的对齐要求
 */
inline int32_t GetTypeAlignment(FieldType type) {
    switch (type) {
        case FieldType::Int8:
        case FieldType::UInt8:
        case FieldType::Bool:
        case FieldType::String:
            return 1;
        case FieldType::Int16:
        case FieldType::UInt16:
        case FieldType::WString:
            return 2;
        case FieldType::Int32:
        case FieldType::UInt32:
        case FieldType::Float:
        case FieldType::Vector2:
        case FieldType::Vector3:
        case FieldType::Vector4:
            return 4;
        case FieldType::Int64:
        case FieldType::UInt64:
        case FieldType::Double:
            return 8;
        default:
            return 1;
    }
}

} // namespace BinTable
