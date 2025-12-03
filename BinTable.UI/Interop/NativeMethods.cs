using System;
using System.Runtime.InteropServices;

namespace BinTable.UI.Interop;

/// <summary>
/// BinTable.Core DLL P/Invoke 声明
/// </summary>
public static class NativeMethods
{
    private const string DllName = "BinTable.Core";

    // ============================================================================
    // 生命周期管理
    // ============================================================================

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_Create();

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern void BinTable_Destroy(IntPtr handle);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern int BinTable_Initialize(IntPtr handle, string schemaDir, string dataDir);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern void BinTable_Shutdown(IntPtr handle);

    // ============================================================================
    // 错误处理
    // ============================================================================

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern int BinTable_GetLastErrorCode(IntPtr handle);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_GetLastError(IntPtr handle);

    // ============================================================================
    // 内存管理
    // ============================================================================

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern void BinTable_FreeString(IntPtr str);

    // ============================================================================
    // Schema 操作
    // ============================================================================

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern int BinTable_GetSchemaCount(IntPtr handle);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_GetSchemaNames(IntPtr handle);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern IntPtr BinTable_GetSchema(IntPtr handle, string name);

    // ============================================================================
    // 表格操作
    // ============================================================================

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern int BinTable_OpenTable(IntPtr handle, string schemaName);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern void BinTable_CloseTable(IntPtr handle);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern int BinTable_SaveTable(IntPtr handle);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern int BinTable_SaveTableAs(IntPtr handle, string filePath);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_GetCurrentTableName(IntPtr handle);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern int BinTable_GetSkipBytes(IntPtr handle);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern void BinTable_SetSkipBytes(IntPtr handle, int bytes);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_GetHeaderHex(IntPtr handle);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern void BinTable_SetHeaderHex(IntPtr handle, string hex);

    // ============================================================================
    // 记录操作
    // ============================================================================

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern int BinTable_GetRecordCount(IntPtr handle);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_GetRecord(IntPtr handle, int index);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_GetRecords(IntPtr handle, int offset, int limit);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_GetFieldValue(IntPtr handle, int recordIndex, int fieldIndex);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern IntPtr BinTable_GetFieldValueByName(IntPtr handle, int recordIndex, string fieldName);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern int BinTable_SetFieldValue(IntPtr handle, int recordIndex, int fieldIndex, string value);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern int BinTable_SetFieldValueByName(IntPtr handle, int recordIndex, string fieldName, string value);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern int BinTable_AddRecord(IntPtr handle);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern int BinTable_DeleteRecord(IntPtr handle, int index);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern int BinTable_DuplicateRecord(IntPtr handle, int index);

    // ============================================================================
    // 数组元素访问
    // ============================================================================

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_GetArrayElement(IntPtr handle, int recordIndex, int fieldIndex, int arrayIndex);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern int BinTable_SetArrayElement(IntPtr handle, int recordIndex, int fieldIndex, int arrayIndex, string value);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_GetArray2DElement(IntPtr handle, int recordIndex, int fieldIndex, int row, int col);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern int BinTable_SetArray2DElement(IntPtr handle, int recordIndex, int fieldIndex, int row, int col, string value);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_GetArray2DRow(IntPtr handle, int recordIndex, int fieldIndex, int row);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern int BinTable_SetArray2DRow(IntPtr handle, int recordIndex, int fieldIndex, int row, string value);

    // ============================================================================
    // 搜索
    // ============================================================================

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern IntPtr BinTable_SearchRecords(IntPtr handle, string keyword, int fieldIndex);

    // ============================================================================
    // 导出
    // ============================================================================

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
    public static extern int BinTable_ExportToCsv(IntPtr handle, string filePath);

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_ExportToJson(IntPtr handle);

    // ============================================================================
    // 版本
    // ============================================================================

    [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr BinTable_GetVersion();

    // ============================================================================
    // 辅助方法
    // ============================================================================

    /// <summary>
    /// 读取并释放从 DLL 返回的字符串 (UTF-8)
    /// </summary>
    public static string? ReadAndFreeString(IntPtr ptr)
    {
        if (ptr == IntPtr.Zero)
            return null;

        try
        {
            // DLL 返回的是 UTF-8 编码的字符串
            // 先找到字符串长度
            int len = 0;
            while (Marshal.ReadByte(ptr, len) != 0)
            {
                len++;
            }

            if (len == 0)
                return string.Empty;

            // 读取字节并用 UTF-8 解码
            byte[] buffer = new byte[len];
            Marshal.Copy(ptr, buffer, 0, len);
            return System.Text.Encoding.UTF8.GetString(buffer);
        }
        finally
        {
            BinTable_FreeString(ptr);
        }
    }
}
