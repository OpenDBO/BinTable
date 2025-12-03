using System.Collections.Generic;
using System.Text.Json;
using System.Text.Json.Serialization;
using BinTable.UI.Models;
using BinTable.UI.Services;

namespace BinTable.UI;

/// <summary>
/// JSON 源生成器上下文 - 用于 AOT 兼容
/// </summary>
[JsonSourceGenerationOptions(
    WriteIndented = true,
    PropertyNameCaseInsensitive = true)]
[JsonSerializable(typeof(AppConfig))]
[JsonSerializable(typeof(TableConfig))]
[JsonSerializable(typeof(List<ChangeLogEntry>))]
[JsonSerializable(typeof(ChangeLogEntry))]
[JsonSerializable(typeof(FieldChange))]
[JsonSerializable(typeof(List<FieldChange>))]
[JsonSerializable(typeof(List<string>))]
[JsonSerializable(typeof(List<int>))]
[JsonSerializable(typeof(TableSchemaInfo))]
[JsonSerializable(typeof(FieldInfo))]
[JsonSerializable(typeof(List<Dictionary<string, JsonElement>>))]
[JsonSerializable(typeof(Dictionary<string, JsonElement>))]
[JsonSerializable(typeof(Dictionary<string, TableConfig>))]
public partial class AppJsonContext : JsonSerializerContext
{
}
