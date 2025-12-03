using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text.Json;

namespace BinTable.UI.Services;

/// <summary>
/// 单个字段变更
/// </summary>
public class FieldChange
{
    public int RecordIndex { get; set; }
    public string RecordId { get; set; } = "";
    public string FieldName { get; set; } = "";
    public string OldValue { get; set; } = "";
    public string NewValue { get; set; } = "";
    public string ChangeType { get; set; } = "Modified"; // Modified, Added, Deleted
}

public class ChangeLogEntry
{
    public DateTime Timestamp { get; set; }
    public string UserNote { get; set; } = "";
    public string BackupFile { get; set; } = "";
    public string ActionSummary { get; set; } = "";
    public string TableName { get; set; } = "";
    public List<FieldChange> Changes { get; set; } = new();
}

public class HistoryService
{
    private readonly string _backupDir = "backups";
    private readonly string _historyFile = "history.json";
    
    public List<ChangeLogEntry> History { get; private set; } = new();

    public HistoryService()
    {
        if (!Directory.Exists(_backupDir))
            Directory.CreateDirectory(_backupDir);
        
        LoadHistory();
    }

    private void LoadHistory()
    {
        if (File.Exists(_historyFile))
        {
            try
            {
                var json = File.ReadAllText(_historyFile);
                History = JsonSerializer.Deserialize(json, AppJsonContext.Default.ListChangeLogEntry) ?? new List<ChangeLogEntry>();
            }
            catch { }
        }
    }

    private void SaveHistory()
    {
        try
        {
            var json = JsonSerializer.Serialize(History, AppJsonContext.Default.ListChangeLogEntry);
            File.WriteAllText(_historyFile, json);
        }
        catch { }
    }

    public string CreateBackup(string originalFilePath, string tableName)
    {
        if (!File.Exists(originalFilePath)) return "";

        string timestamp = DateTime.Now.ToString("yyyyMMdd_HHmmss");
        string backupName = $"{tableName}_{timestamp}.bak";
        string backupPath = Path.Combine(_backupDir, backupName);

        try
        {
            File.Copy(originalFilePath, backupPath, true);
            return backupPath;
        }
        catch (Exception ex)
        {
            return $"Error: {ex.Message}";
        }
    }

    public void AddEntry(string tableName, string backupPath, string userNote, string summary, List<FieldChange>? changes = null)
    {
        var entry = new ChangeLogEntry
        {
            Timestamp = DateTime.Now,
            UserNote = userNote,
            BackupFile = backupPath,
            ActionSummary = summary,
            TableName = tableName,
            Changes = changes ?? new List<FieldChange>()
        };
        
        // Insert at top
        History.Insert(0, entry);
        SaveHistory();
    }

    public bool RestoreBackup(string backupPath, string targetPath)
    {
        if (!File.Exists(backupPath)) return false;

        try
        {
            File.Copy(backupPath, targetPath, true);
            return true;
        }
        catch
        {
            return false;
        }
    }
}
