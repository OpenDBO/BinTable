using System.Collections.Generic;
using System.Text.Json.Serialization;

namespace BinTable.UI.Models;

/// <summary>
/// 字段信息
/// </summary>
public class FieldInfo
{
    [JsonPropertyName("name")]
    public string Name { get; set; } = "";

    [JsonPropertyName("displayName")]
    public string DisplayName { get; set; } = "";

    [JsonPropertyName("description")]
    public string Description { get; set; } = "";

    [JsonPropertyName("type")]
    public string Type { get; set; } = "";

    [JsonPropertyName("offset")]
    public int Offset { get; set; }

    [JsonPropertyName("size")]
    public int Size { get; set; }

    [JsonPropertyName("arrayLength")]
    public int ArrayLength { get; set; }

    [JsonPropertyName("key")]
    public bool IsKey { get; set; }

    [JsonPropertyName("readOnly")]
    public bool IsReadOnly { get; set; }

    [JsonPropertyName("default")]
    public string? DefaultValue { get; set; }

    // 数组支持
    [JsonPropertyName("elementType")]
    public string? ElementType { get; set; }

    [JsonPropertyName("dim1")]
    public int ArrayDim1 { get; set; }

    [JsonPropertyName("dim2")]
    public int ArrayDim2 { get; set; }

    [JsonPropertyName("displayMode")]
    public string? DisplayMode { get; set; }

    /// <summary>
    /// 检查是否为数组类型
    /// </summary>
    public bool IsArrayType => Type == "array" || Type == "array2d";

    /// <summary>
    /// 检查是否为一维数组
    /// </summary>
    public bool IsArray => Type == "array";

    /// <summary>
    /// 检查是否为二维数组
    /// </summary>
    public bool IsArray2D => Type == "array2d";

    /// <summary>
    /// 获取数组显示模式
    /// </summary>
    public ArrayDisplayMode GetDisplayMode()
    {
        return DisplayMode?.ToLower() switch
        {
            "compact" => ArrayDisplayMode.Compact,
            "rowexpanded" or "row" => ArrayDisplayMode.RowExpanded,
            _ => ArrayDisplayMode.Expanded
        };
    }
}

/// <summary>
/// 数组显示模式
/// </summary>
public enum ArrayDisplayMode
{
    /// <summary>
    /// 展开显示: test[0]:0, test[1]:0, test[2]:0
    /// </summary>
    Expanded,

    /// <summary>
    /// 紧凑显示: test[3]: "0,0,0"
    /// </summary>
    Compact,

    /// <summary>
    /// 按行展开(二维数组): test[0][x]:"x,x,x", test[1][x]:"x,x,x"
    /// </summary>
    RowExpanded
}

/// <summary>
/// Schema 信息
/// </summary>
public class TableSchemaInfo
{
    [JsonPropertyName("name")]
    public string Name { get; set; } = "";

    [JsonPropertyName("displayName")]
    public string DisplayName { get; set; } = "";

    [JsonPropertyName("description")]
    public string Description { get; set; } = "";

    [JsonPropertyName("binaryFile")]
    public string BinaryFile { get; set; } = "";

    [JsonPropertyName("alignment")]
    public int Alignment { get; set; }

    [JsonPropertyName("recordSize")]
    public int RecordSize { get; set; }

    [JsonPropertyName("skipBytes")]
    public int SkipBytes { get; set; }

    [JsonPropertyName("fields")]
    public List<FieldInfo> Fields { get; set; } = new();
}
