/**
 * @file TableEngine.cpp
 * @brief 表格引擎实现
 */

#include "BinTable/TableEngine.h"
#include <nlohmann/json.hpp>
#include <filesystem>
#include <sstream>
#include <iomanip>

using json = nlohmann::json;
namespace fs = std::filesystem;

namespace BinTable {

TableEngine::TableEngine()
    : m_initialized(false)
    , m_lastErrorCode(ErrorCode::Success)
{
}

TableEngine::~TableEngine() {
    Shutdown();
}

bool TableEngine::Initialize(const std::string& schemaDir, const std::string& dataDir) {
    ClearError();

    // 保存路径
    m_schemaDir = schemaDir;
    m_dataDir = dataDir;

    // 确保路径末尾有分隔符
    if (!m_schemaDir.empty() && m_schemaDir.back() != '/' && m_schemaDir.back() != '\\') {
        m_schemaDir += '/';
    }
    if (!m_dataDir.empty() && m_dataDir.back() != '/' && m_dataDir.back() != '\\') {
        m_dataDir += '/';
    }

    // 加载所有 Schema
    int32_t count = SchemaRegistry::Instance().LoadFromDirectory(schemaDir);
    if (count == 0) {
        SetError(ErrorCode::InvalidSchema, "No schemas found in directory: " + schemaDir);
        return false;
    }

    m_initialized = true;
    return true;
}

void TableEngine::Shutdown() {
    CloseTable();
    SchemaRegistry::Instance().Clear();
    m_initialized = false;
}

int32_t TableEngine::GetSchemaCount() const {
    return SchemaRegistry::Instance().GetSchemaCount();
}

std::vector<std::string> TableEngine::GetSchemaNames() const {
    return SchemaRegistry::Instance().GetSchemaNames();
}

std::shared_ptr<TableSchema> TableEngine::GetSchema(const std::string& name) const {
    return SchemaRegistry::Instance().GetSchema(name);
}

std::string TableEngine::GetSchemaJson(const std::string& name) const {
    auto schema = GetSchema(name);
    if (!schema) return "{}";
    return schema->ToJson();
}

std::string TableEngine::GetAllSchemasJson() const {
    json j = json::array();
    for (const auto& name : GetSchemaNames()) {
        auto schema = GetSchema(name);
        if (schema) {
            j.push_back(json::parse(schema->ToJson()));
        }
    }
    return j.dump();
}

bool TableEngine::OpenTable(const std::string& schemaName) {
    ClearError();

    if (!m_initialized) {
        SetError(ErrorCode::NotInitialized, "Engine not initialized");
        return false;
    }

    // 获取 Schema
    auto schema = GetSchema(schemaName);
    if (!schema) {
        SetError(ErrorCode::InvalidSchema, "Schema not found: " + schemaName);
        return false;
    }

    // 关闭当前表格
    CloseTable();

    // 创建新表格
    m_currentTable = std::make_unique<Table>();
    m_currentTable->SetSchema(schema);

    // 构建数据文件路径
    std::string dataFile = schema->GetBinaryFile();
    if (dataFile.empty()) {
        dataFile = schemaName + ".bin";
    }

    std::string dataPath = m_dataDir + dataFile;

    // 加载数据
    if (!m_currentTable->LoadFromFile(dataPath)) {
        SetError(ErrorCode::FileNotFound, "Cannot load data file: " + dataPath);
        m_currentTable.reset();
        return false;
    }

    m_currentTableName = schemaName;
    return true;
}

void TableEngine::CloseTable() {
    m_currentTable.reset();
    m_currentTableName.clear();
}

Table* TableEngine::GetCurrentTable() {
    return m_currentTable.get();
}

const Table* TableEngine::GetCurrentTable() const {
    return m_currentTable.get();
}

bool TableEngine::SaveTable() {
    ClearError();

    if (!m_currentTable) {
        SetError(ErrorCode::NotInitialized, "No table open");
        return false;
    }

    auto schema = m_currentTable->GetSchema();
    if (!schema) {
        SetError(ErrorCode::InternalError, "Schema not found");
        return false;
    }

    std::string dataFile = schema->GetBinaryFile();
    if (dataFile.empty()) {
        dataFile = m_currentTableName + ".bin";
    }

    std::string dataPath = m_dataDir + dataFile;
    return SaveTableAs(dataPath);
}

bool TableEngine::SaveTableAs(const std::string& filePath) {
    ClearError();

    if (!m_currentTable) {
        SetError(ErrorCode::NotInitialized, "No table open");
        return false;
    }

    if (!m_currentTable->SaveToFile(filePath)) {
        SetError(ErrorCode::IOError, "Failed to save file: " + filePath);
        return false;
    }

    m_currentTable->SetModified(false);
    return true;
}

int32_t TableEngine::GetSkipBytes() const {
    if (!m_currentTable) return 0;
    auto schema = m_currentTable->GetSchema();
    return schema ? schema->GetSkipBytes() : 0;
}

void TableEngine::SetSkipBytes(int32_t bytes) {
    if (!m_currentTable) {
        SetError(ErrorCode::NotInitialized, "No table opened");
        return;
    }
    auto schema = m_currentTable->GetSchema();
    // Cast away constness to modify skip bytes in runtime (this updates the schema instance)
    if (schema) {
        const_cast<TableSchema*>(schema)->SetSkipBytes(bytes);
        m_currentTable->UpdateHeaderSize(bytes);
        m_currentTable->SetModified(true);
    }
}

std::string TableEngine::GetHeaderHex() const {
    if (!m_currentTable) return "";
    const auto& data = m_currentTable->GetHeaderData();
    if (data.empty()) return "";

    std::ostringstream oss;
    oss << std::hex << std::uppercase << std::setfill('0');
    for (uint8_t b : data) {
        oss << std::setw(2) << static_cast<int>(b);
    }
    return oss.str();
}

void TableEngine::SetHeaderHex(const std::string& hex) {
    if (!m_currentTable) {
        SetError(ErrorCode::NotInitialized, "No table opened");
        return;
    }

    std::vector<uint8_t> data;
    if (!hex.empty()) {
        data.reserve(hex.length() / 2);
        for (size_t i = 0; i + 1 < hex.length(); i += 2) {
            std::string byteString = hex.substr(i, 2);
            try {
                uint8_t byte = static_cast<uint8_t>(std::stoul(byteString, nullptr, 16));
                data.push_back(byte);
            }
            catch (...) {
                break;
            }
        }
    }

    m_currentTable->SetHeaderData(data);

    // Also update schema skip bytes count
    auto schema = m_currentTable->GetSchema();
    if (schema) {
        const_cast<TableSchema*>(schema)->SetSkipBytes(static_cast<int32_t>(data.size()));
    }

    m_currentTable->SetModified(true);
}

int32_t TableEngine::GetRecordCount() const {
    return m_currentTable ? m_currentTable->GetRecordCount() : 0;
}

std::string TableEngine::GetRecordJson(int32_t index) const {
    if (!m_currentTable) return "{}";

    if (index < 0 || index >= m_currentTable->GetRecordCount()) {
        return "{}";
    }

    Record record = m_currentTable->GetRecord(index);
    return record.ToJson();
}

std::string TableEngine::GetRecordsJson(int32_t offset, int32_t limit) const {
    if (!m_currentTable) return "[]";

    json j = json::array();

    int32_t count = m_currentTable->GetRecordCount();
    int32_t start = std::max(0, offset);
    int32_t end = (limit < 0) ? count : std::min(start + limit, count);

    for (int32_t i = start; i < end; ++i) {
        Record record = m_currentTable->GetRecord(i);
        j.push_back(json::parse(record.ToJson()));
    }

    return j.dump();
}

std::string TableEngine::GetFieldValue(int32_t recordIndex, int32_t fieldIndex) const {
    if (!m_currentTable) return "";
    return m_currentTable->GetFieldValue(recordIndex, fieldIndex);
}

std::string TableEngine::GetFieldValue(int32_t recordIndex, const std::string& fieldName) const {
    if (!m_currentTable) return "";

    auto schema = m_currentTable->GetSchema();
    if (!schema) return "";

    int32_t fieldIndex = schema->GetFieldIndex(fieldName);
    return GetFieldValue(recordIndex, fieldIndex);
}

bool TableEngine::SetFieldValue(int32_t recordIndex, int32_t fieldIndex, const std::string& value) {
    ClearError();

    if (!m_currentTable) {
        SetError(ErrorCode::NotInitialized, "No table open");
        return false;
    }

    if (!m_currentTable->SetFieldValue(recordIndex, fieldIndex, value)) {
        SetError(ErrorCode::InvalidIndex, "Failed to set field value");
        return false;
    }

    return true;
}

bool TableEngine::SetFieldValue(int32_t recordIndex, const std::string& fieldName, const std::string& value) {
    if (!m_currentTable) return false;

    auto schema = m_currentTable->GetSchema();
    if (!schema) return false;

    int32_t fieldIndex = schema->GetFieldIndex(fieldName);
    return SetFieldValue(recordIndex, fieldIndex, value);
}

int32_t TableEngine::AddRecord() {
    ClearError();

    if (!m_currentTable) {
        SetError(ErrorCode::NotInitialized, "No table open");
        return -1;
    }

    return m_currentTable->AddRecord();
}

bool TableEngine::DeleteRecord(int32_t index) {
    ClearError();

    if (!m_currentTable) {
        SetError(ErrorCode::NotInitialized, "No table open");
        return false;
    }

    if (!m_currentTable->DeleteRecord(index)) {
        SetError(ErrorCode::InvalidIndex, "Invalid record index");
        return false;
    }

    return true;
}

int32_t TableEngine::DuplicateRecord(int32_t index) {
    ClearError();

    if (!m_currentTable) {
        SetError(ErrorCode::NotInitialized, "No table open");
        return -1;
    }

    return m_currentTable->DuplicateRecord(index);
}

std::string TableEngine::SearchRecords(const std::string& keyword, int32_t fieldIndex) const {
    if (!m_currentTable) return "[]";

    auto results = m_currentTable->Search(keyword, fieldIndex);

    json j = json::array();
    for (int32_t idx : results) {
        j.push_back(idx);
    }

    return j.dump();
}

bool TableEngine::ExportToCsv(const std::string& filePath) const {
    if (!m_currentTable) return false;
    return m_currentTable->ExportToCsv(filePath);
}

std::string TableEngine::ExportToJson() const {
    if (!m_currentTable) return "{}";
    return m_currentTable->ToJson();
}

void TableEngine::SetError(ErrorCode code, const std::string& message) {
    m_lastErrorCode = code;
    m_lastError = message;
}

void TableEngine::ClearError() {
    m_lastErrorCode = ErrorCode::Success;
    m_lastError.clear();
}

} // namespace BinTable
