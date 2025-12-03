/**
 * @file Schema.h
 * @brief Schema 定义 - 运行时反射的核心
 */

#pragma once

#include "Types.h"
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

namespace BinTable {

/**
 * @brief 字段描述符 - 描述单个字段的元信息
 */
struct FieldDescriptor {
    std::string name;           // 字段名 (如 "tblidx")
    std::string displayName;    // 显示名 (如 "ID")
    std::string description;    // 描述
    FieldType type;             // 字段类型
    int32_t offset;             // 在记录中的偏移量 (自动计算)
    int32_t size;               // 字段大小 (字节)
    int32_t arrayLength;        // 数组长度 (用于 string/wstring/bytes)
    bool isKey;                 // 是否主键
    bool isReadOnly;            // 是否只读
    std::string defaultValue;   // 默认值 (JSON 字符串)

    // 数组支持
    FieldType elementType;      // 数组元素类型 (如 UInt32, Float 等)
    int32_t arrayDim1;          // 第一维度大小 (一维数组长度或二维数组行数)
    int32_t arrayDim2;          // 第二维度大小 (仅用于二维数组的列数)
    ArrayDisplayMode displayMode; // UI 显示模式

    FieldDescriptor()
        : type(FieldType::Unknown)
        , offset(0)
        , size(0)
        , arrayLength(0)
        , isKey(false)
        , isReadOnly(false)
        , elementType(FieldType::Unknown)
        , arrayDim1(0)
        , arrayDim2(0)
        , displayMode(ArrayDisplayMode::Expanded)
    {}

    // 获取单个元素的大小
    int32_t GetElementSize() const {
        if (elementType != FieldType::Unknown) {
            return GetDefaultTypeSize(elementType);
        }
        return 0;
    }

    // 获取数组元素总数
    int32_t GetTotalElements() const {
        if (type == FieldType::Array) {
            return arrayDim1;
        } else if (type == FieldType::Array2D) {
            return arrayDim1 * arrayDim2;
        }
        return 0;
    }

    // 检查是否为数组类型
    bool IsArrayType() const {
        return type == FieldType::Array || type == FieldType::Array2D;
    }
};

/**
 * @brief 表格 Schema - 描述整个表格的结构
 */
class TableSchema {
public:
    TableSchema();
    ~TableSchema();

    /**
     * @brief 从 JSON 字符串加载 Schema
     * @param jsonStr JSON 字符串
     * @return 成功返回 true
     */
    bool LoadFromJson(const std::string& jsonStr);

    /**
     * @brief 从 JSON 文件加载 Schema
     * @param filePath 文件路径
     * @return 成功返回 true
     */
    bool LoadFromFile(const std::string& filePath);

    /**
     * @brief 导出为 JSON 字符串
     */
    std::string ToJson() const;

    // ======== Getters ========
    const std::string& GetName() const { return m_name; }
    const std::string& GetDisplayName() const { return m_displayName; }
    const std::string& GetDescription() const { return m_description; }
    const std::string& GetBinaryFile() const { return m_binaryFile; }
    int32_t GetAlignment() const { return m_alignment; }
    int32_t GetRecordSize() const { return m_recordSize; }
    int32_t GetSkipBytes() const { return m_skipBytes; }
    void SetSkipBytes(int32_t bytes) { m_skipBytes = bytes; }
    bool GetForceAlignment() const { return m_forceAlignment; }

    /**
     * @brief 获取记录大小 (字节)
     */
    int32_t GetFieldCount() const { return static_cast<int32_t>(m_fields.size()); }
    const FieldDescriptor* GetField(int32_t index) const;
    const FieldDescriptor* GetFieldByName(const std::string& name) const;
    int32_t GetFieldIndex(const std::string& name) const;
    const std::vector<FieldDescriptor>& GetFields() const { return m_fields; }

    // ======== 错误信息 ========
    const std::string& GetLastError() const { return m_lastError; }

private:
    /**
     * @brief 计算所有字段的偏移量和总记录大小
     */
    void CalculateLayout();

    /**
     * @brief 对齐偏移量
     */
    int32_t AlignOffset(int32_t offset, int32_t alignment) const;

private:
    std::string m_name;              // Schema 名称
    std::string m_displayName;       // 显示名称
    std::string m_description;       // 描述
    std::string m_binaryFile;        // 关联的二进制文件名
    int32_t m_alignment;             // 结构体对齐 (默认4)
    int32_t m_recordSize;            // 单条记录大小 (自动计算)
    int32_t m_skipBytes;             // 跳过的字节数 (文件头/版本信息等, 默认0)
    bool m_forceAlignment;           // 强制所有字段对齐到结构体对齐 (默认false)

    std::vector<FieldDescriptor> m_fields;
    std::unordered_map<std::string, int32_t> m_fieldIndex;  // 名称到索引的映射

    std::string m_lastError;
};

/**
 * @brief Schema 注册表 - 管理所有已加载的 Schema
 */
class SchemaRegistry {
public:
    static SchemaRegistry& Instance();

    /**
     * @brief 从目录加载所有 Schema 文件
     * @param directory Schema 文件目录
     * @return 成功加载的数量
     */
    int32_t LoadFromDirectory(const std::string& directory);

    /**
     * @brief 加载单个 Schema 文件
     */
    bool LoadSchema(const std::string& filePath);

    /**
     * @brief 注册 Schema
     */
    bool RegisterSchema(std::shared_ptr<TableSchema> schema);

    /**
     * @brief 获取 Schema
     */
    std::shared_ptr<TableSchema> GetSchema(const std::string& name) const;

    /**
     * @brief 获取所有 Schema 名称
     */
    std::vector<std::string> GetSchemaNames() const;

    /**
     * @brief 获取 Schema 数量
     */
    int32_t GetSchemaCount() const { return static_cast<int32_t>(m_schemas.size()); }

    /**
     * @brief 清空所有 Schema
     */
    void Clear();

private:
    SchemaRegistry() = default;
    ~SchemaRegistry() = default;
    SchemaRegistry(const SchemaRegistry&) = delete;
    SchemaRegistry& operator=(const SchemaRegistry&) = delete;

private:
    std::unordered_map<std::string, std::shared_ptr<TableSchema>> m_schemas;
};

} // namespace BinTable
