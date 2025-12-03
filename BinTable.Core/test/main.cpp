/**
 * @file main.cpp
 * @brief 测试程序
 */

#include "BinTable/Api.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::cout << "BinTable Core Test" << std::endl;
    std::cout << "Version: " << BinTable_GetVersion() << std::endl;
    std::cout << std::endl;

    // 创建引擎
    BinTableHandle handle = BinTable_Create();
    if (!handle) {
        std::cerr << "Failed to create engine" << std::endl;
        return 1;
    }

    // 获取路径参数
    std::string schemaDir = (argc > 1) ? argv[1] : "schemas";
    std::string dataDir = (argc > 2) ? argv[2] : "data/rdf";

    std::cout << "Schema dir: " << schemaDir << std::endl;
    std::cout << "Data dir: " << dataDir << std::endl;
    std::cout << std::endl;

    // 初始化
    if (!BinTable_Initialize(handle, schemaDir.c_str(), dataDir.c_str())) {
        const char* error = BinTable_GetLastError(handle);
        std::cerr << "Failed to initialize: " << error << std::endl;
        BinTable_FreeString(error);
        BinTable_Destroy(handle);
        return 1;
    }

    // 获取 Schema 列表
    std::cout << "Loaded schemas: " << BinTable_GetSchemaCount(handle) << std::endl;

    const char* names = BinTable_GetSchemaNames(handle);
    std::cout << "Schema names: " << names << std::endl;
    BinTable_FreeString(names);

    std::cout << std::endl;

    // 打开第一个表格
    auto schemaNames = BinTable_GetSchemaNames(handle);
    std::string namesStr = schemaNames;
    BinTable_FreeString(schemaNames);

    // 简单解析第一个名称 (假设格式 ["name1","name2"])
    if (namesStr.length() > 4) {
        size_t start = namesStr.find('"') + 1;
        size_t end = namesStr.find('"', start);
        if (start != std::string::npos && end != std::string::npos) {
            std::string firstName = namesStr.substr(start, end - start);
            std::cout << "Opening table: " << firstName << std::endl;

            if (BinTable_OpenTable(handle, firstName.c_str())) {
                std::cout << "Record count: " << BinTable_GetRecordCount(handle) << std::endl;

                for (int i = 0; i < 3; i++)
                {
                    const char* record = BinTable_GetRecord(handle, i);
                    std::cout << i << "record: " << record << std::endl << std::endl;
                    BinTable_FreeString(record);
                }

                BinTable_CloseTable(handle);
            } else {
                const char* error = BinTable_GetLastError(handle);
                std::cerr << "Failed to open table: " << error << std::endl;
                BinTable_FreeString(error);
            }
        }
    }

    // 清理
    BinTable_Shutdown(handle);
    BinTable_Destroy(handle);

    std::cout << std::endl;
    std::cout << "Test completed." << std::endl;

    return 0;
}
