/**
 * @file Api.h
 * @brief BinTable C API - 供 C# P/Invoke 调用
 *
 * 设计原则：
 * 1. 所有字符串参数和返回值使用 UTF-8 编码
 * 2. 返回的 JSON 字符串需要调用 BinTable_FreeString() 释放
 * 3. 使用句柄模式管理引擎生命周期
 */

#pragma once

#include "Export.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// 类型定义
// ============================================================================

typedef void* BinTableHandle;

// ============================================================================
// 生命周期管理
// ============================================================================

/**
 * @brief 创建表格引擎实例
 * @return 引擎句柄, 失败返回 NULL
 */
BINTABLE_EXPORT BinTableHandle BINTABLE_CALL BinTable_Create(void);

/**
 * @brief 销毁表格引擎实例
 * @param handle 引擎句柄
 */
BINTABLE_EXPORT void BINTABLE_CALL BinTable_Destroy(BinTableHandle handle);

/**
 * @brief 初始化引擎
 * @param handle 引擎句柄
 * @param schemaDir Schema 文件目录 (UTF-8)
 * @param dataDir 数据文件目录 (UTF-8)
 * @return 成功返回 1, 失败返回 0
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_Initialize(
    BinTableHandle handle,
    const char* schemaDir,
    const char* dataDir
);

/**
 * @brief 关闭引擎
 */
BINTABLE_EXPORT void BINTABLE_CALL BinTable_Shutdown(BinTableHandle handle);

// ============================================================================
// 错误处理
// ============================================================================

/**
 * @brief 获取最后一次错误码
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_GetLastErrorCode(BinTableHandle handle);

/**
 * @brief 获取最后一次错误信息
 * @return 错误信息 (UTF-8), 调用者需要 BinTable_FreeString() 释放
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetLastError(BinTableHandle handle);

// ============================================================================
// 内存管理
// ============================================================================

/**
 * @brief 释放由 BinTable 返回的字符串
 * @param str 要释放的字符串
 */
BINTABLE_EXPORT void BINTABLE_CALL BinTable_FreeString(const char* str);

// ============================================================================
// Schema 操作
// ============================================================================

/**
 * @brief 获取 Schema 数量
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_GetSchemaCount(BinTableHandle handle);

/**
 * @brief 获取所有 Schema 名称 (JSON 数组)
 * @return JSON 数组字符串, 需要 BinTable_FreeString() 释放
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetSchemaNames(BinTableHandle handle);

/**
 * @brief 获取指定 Schema (JSON)
 * @param name Schema 名称
 * @return Schema JSON 字符串, 需要 BinTable_FreeString() 释放
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetSchema(
    BinTableHandle handle,
    const char* name
);

// ============================================================================
// 表格操作
// ============================================================================

/**
 * @brief 打开表格
 * @param handle 引擎句柄
 * @param schemaName Schema 名称
 * @return 成功返回 1, 失败返回 0
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_OpenTable(
    BinTableHandle handle,
    const char* schemaName
);

/**
 * @brief 关闭当前表格
 */
BINTABLE_EXPORT void BINTABLE_CALL BinTable_CloseTable(BinTableHandle handle);

/**
 * @brief 保存表格
 * @return 成功返回 1, 失败返回 0
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SaveTable(BinTableHandle handle);

/**
 * @brief 另存为
 * @param filePath 文件路径 (UTF-8)
 * @return 成功返回 1, 失败返回 0
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SaveTableAs(
    BinTableHandle handle,
    const char* filePath
);

/**
* @brief 获取当前表格名称
* @return 表格名称, 需要 BinTable_FreeString() 释放
*/
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetCurrentTableName(BinTableHandle handle);

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_GetSkipBytes(BinTableHandle handle);
BINTABLE_EXPORT void BINTABLE_CALL BinTable_SetSkipBytes(BinTableHandle handle, int32_t bytes);

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetHeaderHex(BinTableHandle handle);
BINTABLE_EXPORT void BINTABLE_CALL BinTable_SetHeaderHex(BinTableHandle handle, const char* hex);

// ============================================================================
// 记录操作
// ============================================================================

/**
 * @brief 获取记录数量
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_GetRecordCount(BinTableHandle handle);

/**
 * @brief 获取单条记录 (JSON)
 * @param index 记录索引
 * @return 记录 JSON, 需要 BinTable_FreeString() 释放
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetRecord(
    BinTableHandle handle,
    int32_t index
);

/**
 * @brief 获取多条记录 (JSON 数组)
 * @param offset 起始位置
 * @param limit 数量限制 (-1 表示全部)
 * @return JSON 数组, 需要 BinTable_FreeString() 释放
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetRecords(
    BinTableHandle handle,
    int32_t offset,
    int32_t limit
);

/**
 * @brief 获取字段值
 * @param recordIndex 记录索引
 * @param fieldIndex 字段索引
 * @return 字段值字符串, 需要 BinTable_FreeString() 释放
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetFieldValue(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex
);

/**
 * @brief 通过字段名获取字段值
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetFieldValueByName(
    BinTableHandle handle,
    int32_t recordIndex,
    const char* fieldName
);

/**
 * @brief 设置字段值
 * @return 成功返回 1, 失败返回 0
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SetFieldValue(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    const char* value
);

/**
 * @brief 通过字段名设置字段值
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SetFieldValueByName(
    BinTableHandle handle,
    int32_t recordIndex,
    const char* fieldName,
    const char* value
);

/**
 * @brief 添加新记录
 * @return 新记录索引, -1 表示失败
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_AddRecord(BinTableHandle handle);

/**
 * @brief 删除记录
 * @return 成功返回 1, 失败返回 0
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_DeleteRecord(
    BinTableHandle handle,
    int32_t index
);

/**
 * @brief 复制记录
 * @return 新记录索引, -1 表示失败
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_DuplicateRecord(
    BinTableHandle handle,
    int32_t index
);

// ============================================================================
// 数组元素访问
// ============================================================================

/**
 * @brief 获取一维数组元素值
 * @param recordIndex 记录索引
 * @param fieldIndex 字段索引
 * @param arrayIndex 数组元素索引
 * @return 元素值字符串, 需要 BinTable_FreeString() 释放
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetArrayElement(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    int32_t arrayIndex
);

/**
 * @brief 设置一维数组元素值
 * @return 成功返回 1, 失败返回 0
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SetArrayElement(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    int32_t arrayIndex,
    const char* value
);

/**
 * @brief 获取二维数组元素值
 * @param recordIndex 记录索引
 * @param fieldIndex 字段索引
 * @param row 行索引
 * @param col 列索引
 * @return 元素值字符串, 需要 BinTable_FreeString() 释放
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetArray2DElement(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    int32_t row,
    int32_t col
);

/**
 * @brief 设置二维数组元素值
 * @return 成功返回 1, 失败返回 0
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SetArray2DElement(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    int32_t row,
    int32_t col,
    const char* value
);

/**
 * @brief 获取二维数组某一行的所有元素 (用于 rowExpanded 显示模式)
 * @return 行数据字符串 (逗号分隔), 需要 BinTable_FreeString() 释放
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetArray2DRow(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    int32_t row
);

/**
 * @brief 设置二维数组某一行的所有元素
 * @param value 行数据字符串 (逗号分隔)
 * @return 成功返回 1, 失败返回 0
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SetArray2DRow(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    int32_t row,
    const char* value
);

// ============================================================================
// 搜索
// ============================================================================

/**
 * @brief 搜索记录
 * @param keyword 搜索关键字
 * @param fieldIndex 字段索引 (-1 表示搜索所有字段)
 * @return 匹配的记录索引数组 (JSON), 需要 BinTable_FreeString() 释放
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_SearchRecords(
    BinTableHandle handle,
    const char* keyword,
    int32_t fieldIndex
);

// ============================================================================
// 导出
// ============================================================================

/**
 * @brief 导出为 CSV
 * @return 成功返回 1, 失败返回 0
 */
BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_ExportToCsv(
    BinTableHandle handle,
    const char* filePath
);

/**
 * @brief 导出为 JSON
 * @return JSON 字符串, 需要 BinTable_FreeString() 释放
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_ExportToJson(BinTableHandle handle);

// ============================================================================
// 版本信息
// ============================================================================

/**
 * @brief 获取库版本
 * @return 版本字符串 (不需要释放)
 */
BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetVersion(void);

#ifdef __cplusplus
}
#endif
