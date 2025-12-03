/**
 * @file TableEngine.h
 * @brief 表格引擎 - 管理所有表格的加载和操作
 */

#pragma once

#include "Table.h"
#include "Schema.h"
#include <memory>
#include <unordered_map>

namespace BinTable {

/**
 * @brief 表格引擎 - 统一管理接口
 */
class TableEngine {
public:
    TableEngine();
    ~TableEngine();

    /**
     * @brief 初始化引擎
     * @param schemaDir Schema 文件目录
     * @param dataDir 数据文件目录
     * @return 成功返回 true
     */
    bool Initialize(const std::string& schemaDir, const std::string& dataDir);

    /**
     * @brief 关闭引擎
     */
    void Shutdown();

    /**
     * @brief 检查是否已初始化
     */
    bool IsInitialized() const { return m_initialized; }

    // ======== Schema 管理 ========
    int32_t GetSchemaCount() const;
    std::vector<std::string> GetSchemaNames() const;
    std::shared_ptr<TableSchema> GetSchema(const std::string& name) const;
    std::string GetSchemaJson(const std::string& name) const;
    std::string GetAllSchemasJson() const;

    // ======== 表格操作 ========

    /**
     * @brief 打开表格 (根据 Schema 名称)
     * @param schemaName Schema 名称
     * @return 成功返回 true
     */
    bool OpenTable(const std::string& schemaName);

    /**
     * @brief 关闭当前表格
     */
    void CloseTable();

    /**
     * @brief 获取当前打开的表格
     */
    Table* GetCurrentTable();
    const Table* GetCurrentTable() const;

    /**
     * @brief 获取当前表格名称
     */
    const std::string& GetCurrentTableName() const { return m_currentTableName; }

    /**
     * @brief 保存当前表格
     */
    bool SaveTable();

    /**
     * @brief 另存为
     */
    bool SaveTableAs(const std::string& filePath);

    // ======== Skip Bytes (Header) ========
    int32_t GetSkipBytes() const;
    void SetSkipBytes(int32_t bytes);

    std::string GetHeaderHex() const;
    void SetHeaderHex(const std::string& hex);

    // ======== 数据操作 (JSON 接口) ========

    /**
     * @brief 获取记录数量
     */
    int32_t GetRecordCount() const;

    /**
     * @brief 获取单条记录 (JSON)
     */
    std::string GetRecordJson(int32_t index) const;

    /**
     * @brief 获取所有记录 (JSON)
     * @param offset 起始位置
     * @param limit 数量限制 (-1 表示全部)
     */
    std::string GetRecordsJson(int32_t offset = 0, int32_t limit = -1) const;

    /**
     * @brief 获取字段值
     */
    std::string GetFieldValue(int32_t recordIndex, int32_t fieldIndex) const;
    std::string GetFieldValue(int32_t recordIndex, const std::string& fieldName) const;

    /**
     * @brief 设置字段值
     */
    bool SetFieldValue(int32_t recordIndex, int32_t fieldIndex, const std::string& value);
    bool SetFieldValue(int32_t recordIndex, const std::string& fieldName, const std::string& value);

    /**
     * @brief 添加记录
     * @return 新记录索引, -1 表示失败
     */
    int32_t AddRecord();

    /**
     * @brief 删除记录
     */
    bool DeleteRecord(int32_t index);

    /**
     * @brief 复制记录
     * @return 新记录索引, -1 表示失败
     */
    int32_t DuplicateRecord(int32_t index);

    /**
     * @brief 搜索记录
     * @return 匹配的记录索引 (JSON 数组)
     */
    std::string SearchRecords(const std::string& keyword, int32_t fieldIndex = -1) const;

    // ======== 导出 ========
    bool ExportToCsv(const std::string& filePath) const;
    std::string ExportToJson() const;

    // ======== 错误处理 ========
    ErrorCode GetLastErrorCode() const { return m_lastErrorCode; }
    const std::string& GetLastError() const { return m_lastError; }

private:
    void SetError(ErrorCode code, const std::string& message);
    void ClearError();

private:
    bool m_initialized;
    std::string m_schemaDir;
    std::string m_dataDir;

    std::string m_currentTableName;
    std::unique_ptr<Table> m_currentTable;

    ErrorCode m_lastErrorCode;
    std::string m_lastError;
};

} // namespace BinTable
