using System;
using System.Collections.Generic;
using System.Text.Json;
using BinTable.UI.Interop;
using BinTable.UI.Models;

namespace BinTable.UI.Services;

/// <summary>
/// 表格服务 - 封装 DLL 调用
/// </summary>
public class TableService : IDisposable
{
    private IntPtr _handle;
    private bool _disposed;

    public TableService()
    {
        _handle = NativeMethods.BinTable_Create();
        if (_handle == IntPtr.Zero)
            throw new Exception("Failed to create BinTable engine");
    }

    ~TableService()
    {
        Dispose(false);
    }

    public void Dispose()
    {
        Dispose(true);
        GC.SuppressFinalize(this);
    }

    protected virtual void Dispose(bool disposing)
    {
        if (!_disposed)
        {
            if (_handle != IntPtr.Zero)
            {
                NativeMethods.BinTable_Destroy(_handle);
                _handle = IntPtr.Zero;
            }
            _disposed = true;
        }
    }

    /// <summary>
    /// 获取版本信息
    /// </summary>
    public string GetVersion()
    {
        var ptr = NativeMethods.BinTable_GetVersion();
        return System.Runtime.InteropServices.Marshal.PtrToStringAnsi(ptr) ?? "Unknown";
    }

    /// <summary>
    /// 初始化引擎
    /// </summary>
    public bool Initialize(string schemaDir, string dataDir)
    {
        return NativeMethods.BinTable_Initialize(_handle, schemaDir, dataDir) != 0;
    }

    /// <summary>
    /// 关闭引擎
    /// </summary>
    public void Shutdown()
    {
        NativeMethods.BinTable_Shutdown(_handle);
    }

    /// <summary>
    /// 获取最后错误信息
    /// </summary>
    public string GetLastError()
    {
        return NativeMethods.ReadAndFreeString(NativeMethods.BinTable_GetLastError(_handle)) ?? "";
    }

    /// <summary>
    /// 获取 Schema 数量
    /// </summary>
    public int GetSchemaCount()
    {
        return NativeMethods.BinTable_GetSchemaCount(_handle);
    }

    /// <summary>
    /// 获取所有 Schema 名称
    /// </summary>
    public List<string> GetSchemaNames()
    {
        var json = NativeMethods.ReadAndFreeString(NativeMethods.BinTable_GetSchemaNames(_handle));
        if (string.IsNullOrEmpty(json))
            return new List<string>();

        try
        {
            return JsonSerializer.Deserialize(json, AppJsonContext.Default.ListString) ?? new List<string>();
        }
        catch
        {
            return new List<string>();
        }
    }

    /// <summary>
    /// 获取 Schema 详情
    /// </summary>
    public TableSchemaInfo? GetSchema(string name)
    {
        var json = NativeMethods.ReadAndFreeString(NativeMethods.BinTable_GetSchema(_handle, name));
        if (string.IsNullOrEmpty(json))
            return null;

        try
        {
            return JsonSerializer.Deserialize(json, AppJsonContext.Default.TableSchemaInfo);
        }
        catch (Exception ex)
        {
            // 保存错误信息供调试
            LastSchemaError = $"Error: {ex.Message}\nJSON length: {json.Length}\nJSON preview: {(json.Length > 500 ? json.Substring(0, 500) + "..." : json)}";
            return null;
        }
    }

    /// <summary>
    /// 最后的 Schema 解析错误 (调试用)
    /// </summary>
    public string? LastSchemaError { get; private set; }

    /// <summary>
    /// 打开表格
    /// </summary>
    public bool OpenTable(string schemaName)
    {
        return NativeMethods.BinTable_OpenTable(_handle, schemaName) != 0;
    }

    /// <summary>
    /// 关闭表格
    /// </summary>
    public void CloseTable()
    {
        NativeMethods.BinTable_CloseTable(_handle);
    }

    /// <summary>
    /// 保存表格
    /// </summary>
    public bool SaveTable()
    {
        return NativeMethods.BinTable_SaveTable(_handle) != 0;
    }

    /// <summary>
    /// 另存为
    /// </summary>
    public bool SaveTableAs(string filePath)
    {
        return NativeMethods.BinTable_SaveTableAs(_handle, filePath) != 0;
    }

    /// <summary>
    /// 获取当前表格名称
    /// </summary>
    public string GetCurrentTableName()
    {
        return NativeMethods.ReadAndFreeString(NativeMethods.BinTable_GetCurrentTableName(_handle)) ?? "";
    }

    /// <summary>
    /// 获取跳过的字节数
    /// </summary>
    public int GetSkipBytes()
    {
        return NativeMethods.BinTable_GetSkipBytes(_handle);
    }

    /// <summary>
    /// 设置跳过的字节数
    /// </summary>
    public void SetSkipBytes(int bytes)
    {
        NativeMethods.BinTable_SetSkipBytes(_handle, bytes);
    }

    /// <summary>
    /// 获取头部十六进制数据
    /// </summary>
    public string GetHeaderHex()
    {
        return NativeMethods.ReadAndFreeString(NativeMethods.BinTable_GetHeaderHex(_handle)) ?? "";
    }

    /// <summary>
    /// 设置头部十六进制数据
    /// </summary>
    public void SetHeaderHex(string hex)
    {
        NativeMethods.BinTable_SetHeaderHex(_handle, hex);
    }

    /// <summary>
    /// 获取记录数量
    /// </summary>
    public int GetRecordCount()
    {
        return NativeMethods.BinTable_GetRecordCount(_handle);
    }

    /// <summary>
    /// 获取记录 (JSON)
    /// </summary>
    public string GetRecordJson(int index)
    {
        return NativeMethods.ReadAndFreeString(NativeMethods.BinTable_GetRecord(_handle, index)) ?? "{}";
    }

    /// <summary>
    /// 获取多条记录 (JSON)
    /// </summary>
    public string GetRecordsJson(int offset = 0, int limit = -1)
    {
        return NativeMethods.ReadAndFreeString(NativeMethods.BinTable_GetRecords(_handle, offset, limit)) ?? "[]";
    }

    /// <summary>
    /// 获取字段值
    /// </summary>
    public string GetFieldValue(int recordIndex, int fieldIndex)
    {
        return NativeMethods.ReadAndFreeString(NativeMethods.BinTable_GetFieldValue(_handle, recordIndex, fieldIndex)) ?? "";
    }

    /// <summary>
    /// 获取字段值 (按名称)
    /// </summary>
    public string GetFieldValue(int recordIndex, string fieldName)
    {
        return NativeMethods.ReadAndFreeString(NativeMethods.BinTable_GetFieldValueByName(_handle, recordIndex, fieldName)) ?? "";
    }

    /// <summary>
    /// 设置字段值
    /// </summary>
    public bool SetFieldValue(int recordIndex, int fieldIndex, string value)
    {
        return NativeMethods.BinTable_SetFieldValue(_handle, recordIndex, fieldIndex, value) != 0;
    }

    /// <summary>
    /// 设置字段值 (按名称)
    /// </summary>
    public bool SetFieldValue(int recordIndex, string fieldName, string value)
    {
        return NativeMethods.BinTable_SetFieldValueByName(_handle, recordIndex, fieldName, value) != 0;
    }

    /// <summary>
    /// 添加记录
    /// </summary>
    public int AddRecord()
    {
        return NativeMethods.BinTable_AddRecord(_handle);
    }

    /// <summary>
    /// 删除记录
    /// </summary>
    public bool DeleteRecord(int index)
    {
        return NativeMethods.BinTable_DeleteRecord(_handle, index) != 0;
    }

    /// <summary>
    /// 复制记录
    /// </summary>
    public int DuplicateRecord(int index)
    {
        return NativeMethods.BinTable_DuplicateRecord(_handle, index);
    }

    /// <summary>
    /// 搜索记录
    /// </summary>
    public List<int> SearchRecords(string keyword, int fieldIndex = -1)
    {
        var json = NativeMethods.ReadAndFreeString(NativeMethods.BinTable_SearchRecords(_handle, keyword, fieldIndex));
        if (string.IsNullOrEmpty(json))
            return new List<int>();

        try
        {
            return JsonSerializer.Deserialize(json, AppJsonContext.Default.ListInt32) ?? new List<int>();
        }
        catch
        {
            return new List<int>();
        }
    }

    /// <summary>
    /// 导出为 CSV
    /// </summary>
    public bool ExportToCsv(string filePath)
    {
        return NativeMethods.BinTable_ExportToCsv(_handle, filePath) != 0;
    }

    /// <summary>
    /// 导出为 JSON
    /// </summary>
    public string ExportToJson()
    {
        return NativeMethods.ReadAndFreeString(NativeMethods.BinTable_ExportToJson(_handle)) ?? "{}";
    }
}
