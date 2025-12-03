/**
 * @file Table.h
 * @brief 表格数据容器 - 存储和操作表格数据
 */

#pragma once

#include "Schema.h"
#include <vector>
#include <memory>
#include <functional>

namespace BinTable {

/**
 * @brief 单条记录的访问器
 */
class Record {
public:
    Record(const TableSchema* schema, uint8_t* data);
    Record(const TableSchema* schema, const uint8_t* data);

    // ======== 通用访问 (返回 JSON 字符串) ========
    std::string GetValue(int32_t fieldIndex) const;
    std::string GetValue(const std::string& fieldName) const;
    bool SetValue(int32_t fieldIndex, const std::string& value);
    bool SetValue(const std::string& fieldName, const std::string& value);

    // ======== 类型化访问 ========
    int32_t GetInt32(int32_t fieldIndex) const;
    uint32_t GetUInt32(int32_t fieldIndex) const;
    int64_t GetInt64(int32_t fieldIndex) const;
    uint64_t GetUInt64(int32_t fieldIndex) const;
    float GetFloat(int32_t fieldIndex) const;
    double GetDouble(int32_t fieldIndex) const;
    bool GetBool(int32_t fieldIndex) const;
    std::string GetString(int32_t fieldIndex) const;
    std::wstring GetWString(int32_t fieldIndex) const;

    void SetInt32(int32_t fieldIndex, int32_t value);
    void SetUInt32(int32_t fieldIndex, uint32_t value);
    void SetFloat(int32_t fieldIndex, float value);
    void SetBool(int32_t fieldIndex, bool value);
    void SetString(int32_t fieldIndex, const std::string& value);
    void SetWString(int32_t fieldIndex, const std::wstring& value);

    // ======== 向量访问 ========
    void GetVector3(int32_t fieldIndex, float* x, float* y, float* z) const;
    void SetVector3(int32_t fieldIndex, float x, float y, float z);

    // ======== 数组访问 ========
    /**
     * @brief 获取一维数组元素值
     * @param fieldIndex 字段索引
     * @param arrayIndex 数组索引
     */
    std::string GetArrayElement(int32_t fieldIndex, int32_t arrayIndex) const;
    bool SetArrayElement(int32_t fieldIndex, int32_t arrayIndex, const std::string& value);

    /**
     * @brief 获取二维数组元素值
     * @param fieldIndex 字段索引
     * @param row 行索引
     * @param col 列索引
     */
    std::string GetArray2DElement(int32_t fieldIndex, int32_t row, int32_t col) const;
    bool SetArray2DElement(int32_t fieldIndex, int32_t row, int32_t col, const std::string& value);

    /**
     * @brief 获取二维数组某一行的所有元素 (用于 rowExpanded 显示模式)
     * @param fieldIndex 字段索引
     * @param row 行索引
     */
    std::string GetArray2DRow(int32_t fieldIndex, int32_t row) const;
    bool SetArray2DRow(int32_t fieldIndex, int32_t row, const std::string& value);

    // ======== 原始数据访问 ========
    const uint8_t* GetRawData() const { return m_data; }
    uint8_t* GetMutableRawData() { return m_mutableData; }
    int32_t GetSize() const { return m_schema->GetRecordSize(); }

    // ======== 转换为 JSON ========
    std::string ToJson() const;

private:
    const uint8_t* GetFieldPtr(int32_t fieldIndex) const;
    uint8_t* GetMutableFieldPtr(int32_t fieldIndex);

    // 数组辅助方法
    std::string GetArrayValue(int32_t fieldIndex) const;
    std::string GetArray2DValue(int32_t fieldIndex) const;
    bool SetArrayValue(int32_t fieldIndex, const std::string& value);
    bool SetArray2DValue(int32_t fieldIndex, const std::string& value);
    std::string GetElementValueString(const uint8_t* ptr, FieldType type) const;
    void SetElementValue(uint8_t* ptr, FieldType type, const std::string& value);

private:
    const TableSchema* m_schema;
    const uint8_t* m_data;
    uint8_t* m_mutableData;
};

/**
 * @brief 表格数据容器
 */
class Table {
public:
    Table();
    ~Table();

    /**
     * @brief 绑定 Schema
     */
    void SetSchema(std::shared_ptr<TableSchema> schema);
    const TableSchema* GetSchema() const { return m_schema.get(); }

    /**
     * @brief 从二进制文件加载
     * @param filePath 文件路径
     * @return 成功返回 true
     */
    bool LoadFromFile(const std::string& filePath);

    /**
     * @brief 保存到二进制文件
     * @param filePath 文件路径
     * @return 成功返回 true
     */
    bool SaveToFile(const std::string& filePath) const;

    /**
     * @brief 从内存加载
     */
    bool LoadFromMemory(const uint8_t* data, size_t size);

    // ======== 记录操作 ========
    int32_t GetRecordCount() const { return static_cast<int32_t>(m_records.size()); }

    Record GetRecord(int32_t index);
    Record GetRecord(int32_t index) const;

    /**
     * @brief 添加新记录 (初始化为0)
     * @return 新记录的索引
     */
    int32_t AddRecord();

    /**
     * @brief 删除记录
     */
    bool DeleteRecord(int32_t index);

    /**
     * @brief 复制记录
     * @return 新记录的索引
     */
    int32_t DuplicateRecord(int32_t index);

    /**
     * @brief 清空所有记录
     */
    void Clear();

    // ======== 字段访问快捷方式 ========
    std::string GetFieldValue(int32_t recordIndex, int32_t fieldIndex) const;
    bool SetFieldValue(int32_t recordIndex, int32_t fieldIndex, const std::string& value);

    // ======== 搜索 ========
    std::vector<int32_t> Search(const std::string& keyword, int32_t fieldIndex = -1) const;

    // ======== 导出 ========
    std::string ToJson() const;
    bool ExportToCsv(const std::string& filePath) const;

    // ======== 状态 ========
    bool IsModified() const { return m_modified; }
    void SetModified(bool modified) { m_modified = modified; }

    const std::string& GetLastError() const { return m_lastError; }

    // ======== Header Data ========
    const std::vector<uint8_t>& GetHeaderData() const { return m_headerData; }
    void SetHeaderData(const std::vector<uint8_t>& data) { m_headerData = data; }
    void UpdateHeaderSize(int32_t newSize);

private:
    std::shared_ptr<TableSchema> m_schema;
    std::vector<std::vector<uint8_t>> m_records;
    std::vector<uint8_t> m_headerData;
    bool m_modified;
    std::string m_lastError;
};

} // namespace BinTable
