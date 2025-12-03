/**
 * @file Api.cpp
 * @brief C API 实现
 */

#include "BinTable/Api.h"
#include "BinTable/TableEngine.h"
#include <cstring>
#include <mutex>

using namespace BinTable;

// 版本信息
static const char* g_version = "1.0.0";

// 字符串分配 (需要调用 BinTable_FreeString 释放)
static char* AllocString(const std::string& str) {
    char* result = new char[str.size() + 1];
    std::memcpy(result, str.c_str(), str.size() + 1);
    return result;
}

// ============================================================================
// 生命周期管理
// ============================================================================

BINTABLE_EXPORT BinTableHandle BINTABLE_CALL BinTable_Create(void) {
    try {
        return new TableEngine();
    } catch (...) {
        return nullptr;
    }
}

BINTABLE_EXPORT void BINTABLE_CALL BinTable_Destroy(BinTableHandle handle) {
    if (handle) {
        delete static_cast<TableEngine*>(handle);
    }
}

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_Initialize(
    BinTableHandle handle,
    const char* schemaDir,
    const char* dataDir
) {
    if (!handle || !schemaDir || !dataDir) return 0;

    auto* engine = static_cast<TableEngine*>(handle);
    return engine->Initialize(schemaDir, dataDir) ? 1 : 0;
}

BINTABLE_EXPORT void BINTABLE_CALL BinTable_Shutdown(BinTableHandle handle) {
    if (handle) {
        static_cast<TableEngine*>(handle)->Shutdown();
    }
}

// ============================================================================
// 错误处理
// ============================================================================

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_GetLastErrorCode(BinTableHandle handle) {
    if (!handle) return static_cast<int32_t>(ErrorCode::NotInitialized);
    return static_cast<int32_t>(static_cast<TableEngine*>(handle)->GetLastErrorCode());
}

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetLastError(BinTableHandle handle) {
    if (!handle) return AllocString("Invalid handle");
    return AllocString(static_cast<TableEngine*>(handle)->GetLastError());
}

// ============================================================================
// 内存管理
// ============================================================================

BINTABLE_EXPORT void BINTABLE_CALL BinTable_FreeString(const char* str) {
    delete[] str;
}

// ============================================================================
// Schema 操作
// ============================================================================

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_GetSchemaCount(BinTableHandle handle) {
    if (!handle) return 0;
    return static_cast<TableEngine*>(handle)->GetSchemaCount();
}

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetSchemaNames(BinTableHandle handle) {
    if (!handle) return AllocString("[]");

    auto* engine = static_cast<TableEngine*>(handle);
    auto names = engine->GetSchemaNames();

    std::string json = "[";
    for (size_t i = 0; i < names.size(); ++i) {
        if (i > 0) json += ",";
        json += "\"" + names[i] + "\"";
    }
    json += "]";

    return AllocString(json);
}

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetSchema(
    BinTableHandle handle,
    const char* name
) {
    if (!handle || !name) return AllocString("{}");
    return AllocString(static_cast<TableEngine*>(handle)->GetSchemaJson(name));
}

// ============================================================================
// 表格操作
// ============================================================================

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_OpenTable(
    BinTableHandle handle,
    const char* schemaName
) {
    if (!handle || !schemaName) return 0;
    return static_cast<TableEngine*>(handle)->OpenTable(schemaName) ? 1 : 0;
}

BINTABLE_EXPORT void BINTABLE_CALL BinTable_CloseTable(BinTableHandle handle) {
    if (handle) {
        static_cast<TableEngine*>(handle)->CloseTable();
    }
}

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SaveTable(BinTableHandle handle) {
    if (!handle) return 0;
    return static_cast<TableEngine*>(handle)->SaveTable() ? 1 : 0;
}

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SaveTableAs(
    BinTableHandle handle,
    const char* filePath
) {
    if (!handle || !filePath) return 0;
    return static_cast<TableEngine*>(handle)->SaveTableAs(filePath) ? 1 : 0;
}

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetCurrentTableName(BinTableHandle handle) {
    if (!handle) return AllocString("");
    return AllocString(static_cast<TableEngine*>(handle)->GetCurrentTableName());
}

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_GetSkipBytes(BinTableHandle handle) {
    if (!handle) return 0;
    return static_cast<TableEngine*>(handle)->GetSkipBytes();
}

BINTABLE_EXPORT void BINTABLE_CALL BinTable_SetSkipBytes(BinTableHandle handle, int32_t bytes) {
    static_cast<TableEngine*>(handle)->SetSkipBytes(bytes);
}

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetHeaderHex(BinTableHandle handle) {
    if (!handle) return AllocString("");
    return AllocString(static_cast<TableEngine*>(handle)->GetHeaderHex());
}

BINTABLE_EXPORT void BINTABLE_CALL BinTable_SetHeaderHex(BinTableHandle handle, const char* hex) {
    if (handle && hex) {
        static_cast<TableEngine*>(handle)->SetHeaderHex(hex);
    }
}

// ============================================================================
// 记录操作
// ============================================================================

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_GetRecordCount(BinTableHandle handle) {
    if (!handle) return 0;
    return static_cast<TableEngine*>(handle)->GetRecordCount();
}

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetRecord(
    BinTableHandle handle,
    int32_t index
) {
    if (!handle) return AllocString("{}");
    return AllocString(static_cast<TableEngine*>(handle)->GetRecordJson(index));
}

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetRecords(
    BinTableHandle handle,
    int32_t offset,
    int32_t limit
) {
    if (!handle) return AllocString("[]");
    return AllocString(static_cast<TableEngine*>(handle)->GetRecordsJson(offset, limit));
}

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetFieldValue(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex
) {
    if (!handle) return AllocString("");
    return AllocString(static_cast<TableEngine*>(handle)->GetFieldValue(recordIndex, fieldIndex));
}

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetFieldValueByName(
    BinTableHandle handle,
    int32_t recordIndex,
    const char* fieldName
) {
    if (!handle || !fieldName) return AllocString("");
    return AllocString(static_cast<TableEngine*>(handle)->GetFieldValue(recordIndex, fieldName));
}

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SetFieldValue(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    const char* value
) {
    if (!handle || !value) return 0;
    return static_cast<TableEngine*>(handle)->SetFieldValue(recordIndex, fieldIndex, value) ? 1 : 0;
}

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SetFieldValueByName(
    BinTableHandle handle,
    int32_t recordIndex,
    const char* fieldName,
    const char* value
) {
    if (!handle || !fieldName || !value) return 0;
    return static_cast<TableEngine*>(handle)->SetFieldValue(recordIndex, fieldName, value) ? 1 : 0;
}

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_AddRecord(BinTableHandle handle) {
    if (!handle) return -1;
    return static_cast<TableEngine*>(handle)->AddRecord();
}

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_DeleteRecord(
    BinTableHandle handle,
    int32_t index
) {
    if (!handle) return 0;
    return static_cast<TableEngine*>(handle)->DeleteRecord(index) ? 1 : 0;
}

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_DuplicateRecord(
    BinTableHandle handle,
    int32_t index
) {
    if (!handle) return -1;
    return static_cast<TableEngine*>(handle)->DuplicateRecord(index);
}

// ============================================================================
// 数组元素访问
// ============================================================================

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetArrayElement(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    int32_t arrayIndex
) {
    if (!handle) return AllocString("");
    auto* engine = static_cast<TableEngine*>(handle);
    auto* table = engine->GetCurrentTable();
    if (!table) return AllocString("");
    
    Record record = table->GetRecord(recordIndex);
    return AllocString(record.GetArrayElement(fieldIndex, arrayIndex));
}

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SetArrayElement(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    int32_t arrayIndex,
    const char* value
) {
    if (!handle || !value) return 0;
    auto* engine = static_cast<TableEngine*>(handle);
    auto* table = engine->GetCurrentTable();
    if (!table) return 0;
    
    Record record = table->GetRecord(recordIndex);
    if (record.SetArrayElement(fieldIndex, arrayIndex, value)) {
        table->SetModified(true);
        return 1;
    }
    return 0;
}

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetArray2DElement(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    int32_t row,
    int32_t col
) {
    if (!handle) return AllocString("");
    auto* engine = static_cast<TableEngine*>(handle);
    auto* table = engine->GetCurrentTable();
    if (!table) return AllocString("");
    
    Record record = table->GetRecord(recordIndex);
    return AllocString(record.GetArray2DElement(fieldIndex, row, col));
}

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SetArray2DElement(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    int32_t row,
    int32_t col,
    const char* value
) {
    if (!handle || !value) return 0;
    auto* engine = static_cast<TableEngine*>(handle);
    auto* table = engine->GetCurrentTable();
    if (!table) return 0;
    
    Record record = table->GetRecord(recordIndex);
    if (record.SetArray2DElement(fieldIndex, row, col, value)) {
        table->SetModified(true);
        return 1;
    }
    return 0;
}

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetArray2DRow(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    int32_t row
) {
    if (!handle) return AllocString("");
    auto* engine = static_cast<TableEngine*>(handle);
    auto* table = engine->GetCurrentTable();
    if (!table) return AllocString("");
    
    Record record = table->GetRecord(recordIndex);
    return AllocString(record.GetArray2DRow(fieldIndex, row));
}

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_SetArray2DRow(
    BinTableHandle handle,
    int32_t recordIndex,
    int32_t fieldIndex,
    int32_t row,
    const char* value
) {
    if (!handle || !value) return 0;
    auto* engine = static_cast<TableEngine*>(handle);
    auto* table = engine->GetCurrentTable();
    if (!table) return 0;
    
    Record record = table->GetRecord(recordIndex);
    if (record.SetArray2DRow(fieldIndex, row, value)) {
        table->SetModified(true);
        return 1;
    }
    return 0;
}

// ============================================================================
// 搜索
// ============================================================================

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_SearchRecords(
    BinTableHandle handle,
    const char* keyword,
    int32_t fieldIndex
) {
    if (!handle || !keyword) return AllocString("[]");
    return AllocString(static_cast<TableEngine*>(handle)->SearchRecords(keyword, fieldIndex));
}

// ============================================================================
// 导出
// ============================================================================

BINTABLE_EXPORT int32_t BINTABLE_CALL BinTable_ExportToCsv(
    BinTableHandle handle,
    const char* filePath
) {
    if (!handle || !filePath) return 0;
    return static_cast<TableEngine*>(handle)->ExportToCsv(filePath) ? 1 : 0;
}

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_ExportToJson(BinTableHandle handle) {
    if (!handle) return AllocString("{}");
    return AllocString(static_cast<TableEngine*>(handle)->ExportToJson());
}

// ============================================================================
// 版本信息
// ============================================================================

BINTABLE_EXPORT const char* BINTABLE_CALL BinTable_GetVersion(void) {
    return g_version;
}
