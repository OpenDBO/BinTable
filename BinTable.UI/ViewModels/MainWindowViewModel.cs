using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
using System.Reactive;
using System.Reactive.Linq;
using System.Text.Json;
using System.Threading.Tasks;
using Avalonia.Controls;
using ReactiveUI;
using ReactiveUI.Fody.Helpers;
using BinTable.UI.Models;
using BinTable.UI.Services;

namespace BinTable.UI.ViewModels;

public class MainWindowViewModel : ViewModelBase, IDisposable
{
    private TableService? _tableService;
    private readonly ConfigService _configService;
    private readonly IconService _iconService;
    private readonly HistoryService _historyService;
    private TableSchemaInfo? _currentSchema;
    private string _dataDir = "";
    
    private List<TableRecord> _allRecords = new();
    private Dictionary<int, Dictionary<string, string>> _originalSnapshot = new();
    private List<FieldChange> _deletedRecords = new();

    // ======== Properties ========
    [Reactive] public string Title { get; set; } = "Table Editor";
    [Reactive] public string StatusMessage { get; set; } = "Ready";
    
    [Reactive] public bool IsTableOpen { get; set; }
    [Reactive] public string? CurrentTableName { get; set; }
    [Reactive] public int RecordCount { get; set; }
    [Reactive] public string SearchKeyword { get; set; } = "";
    
    // Tab Control
    [Reactive] public int SelectedTabIndex { get; set; } = 0;

    // Configurable Fields
    [Reactive] public string ConfigIdField { get; set; } = "tblidx";
    [Reactive] public string ConfigNameField { get; set; } = "szName";
    [Reactive] public string ConfigIconField { get; set; } = "";
    [Reactive] public string ExtraSearchField { get; set; } = "";

            // Tool Settings

            [Reactive] public bool ShowSkipBytes { get; set; }

            [Reactive] public string HeaderHexValue { get; set; } = "";

            // Available Fields for ComboBox selection

            public ObservableCollection<string> TableFields { get; } = new();

        

            // Version Control
    [Reactive] public string UpdateNote { get; set; } = "";
    [Reactive] public ChangeLogEntry? SelectedHistoryEntry { get; set; }
    public ObservableCollection<ChangeLogEntry> HistoryLog => new(_historyService.History);
    
    // Callback for showing change details window
    public Action<ChangeLogEntry>? ShowChangeDetailsWindow { get; set; }
    
    // Language
    [Reactive] public bool IsEnglish { get; set; } = true;
    [Reactive] public bool IsChinese { get; set; } = false;
    
    // Field Display Mode
    [Reactive] public bool IsEnglishFieldNames { get; set; } = false;

            // Table Data (Filtered)

            public ObservableCollection<TableRecord> Records { get; } = new();

        

            [Reactive] public TableRecord? SelectedRecord { get; set; }

        

            public ObservableCollection<FieldViewModel> SelectedRecordFields { get; } = new();

        

            // ======== Commands ========

            public ReactiveCommand<string, Unit> OpenTableCommand { get; }

            public ReactiveCommand<Unit, Unit> SaveTableCommand { get; }

            public ReactiveCommand<Unit, Unit> SaveTableAsCommand { get; }

            

            public ReactiveCommand<Unit, Unit> AddRecordCommand { get; }

            public ReactiveCommand<Unit, Unit> DeleteRecordCommand { get; }

            

            public ReactiveCommand<Unit, Unit> SearchCommand { get; }

            public ReactiveCommand<Unit, Unit> RefreshCommand { get; }

            public ReactiveCommand<Unit, Unit> ApplyConfigCommand { get; }

            public ReactiveCommand<string, Unit> RestoreBackupCommand { get; }

            public ReactiveCommand<ChangeLogEntry, Unit> ViewChangesCommand { get; }
    public ReactiveCommand<string, Unit> SetLanguageCommand { get; }

        

            public Func<string, Task<string?>>? SaveFileDialogAsync { get; set; }

        

            public MainWindowViewModel()

            {

                _tableService = new TableService();

                _configService = ConfigService.Instance;

                _iconService = new IconService();

                _historyService = new HistoryService();

                

                ShowSkipBytes = _configService.Config.ShowSkipBytes;
        
        // Initialize language from config
        var lang = _configService.Config.Language;
        IsEnglish = lang == "en";
        IsChinese = lang == "zh";
        LocalizationService.Instance.CurrentLanguage = lang;

                this.WhenAnyValue(x => x.ShowSkipBytes).Subscribe(v => {

                     _configService.Config.ShowSkipBytes = v;

                     _configService.Save();

                });

                

                this.WhenAnyValue(x => x.HeaderHexValue)

                    .Skip(1) // Skip initial load

                    .Throttle(TimeSpan.FromMilliseconds(300))

                    .ObserveOn(RxApp.MainThreadScheduler)

                    .Subscribe(v => {

                        if (IsTableOpen && _tableService != null)

                        {

                            _tableService.SetHeaderHex(v);

                        }

                    });

        

                OpenTableCommand = ReactiveCommand.CreateFromTask<string>(OpenTableAsync);

                
        SaveTableCommand = ReactiveCommand.Create(SaveTable, this.WhenAnyValue(x => x.IsTableOpen));
        SaveTableAsCommand = ReactiveCommand.CreateFromTask(SaveTableAsAsync, this.WhenAnyValue(x => x.IsTableOpen));
        
        AddRecordCommand = ReactiveCommand.Create(DuplicateRecord, this.WhenAnyValue(x => x.SelectedRecord).Select(r => r != null));
        DeleteRecordCommand = ReactiveCommand.Create(DeleteRecord, this.WhenAnyValue(x => x.SelectedRecord).Select(r => r != null));
        
        SearchCommand = ReactiveCommand.Create(Search, this.WhenAnyValue(x => x.IsTableOpen));
        RefreshCommand = ReactiveCommand.Create(RefreshRecords, this.WhenAnyValue(x => x.IsTableOpen));
        ApplyConfigCommand = ReactiveCommand.Create(ApplyConfig, this.WhenAnyValue(x => x.IsTableOpen));
        RestoreBackupCommand = ReactiveCommand.Create<string>(RestoreBackup);
        ViewChangesCommand = ReactiveCommand.Create<ChangeLogEntry>(entry =>
        {
            if (entry != null) ShowChangeDetailsWindow?.Invoke(entry);
        });
        SetLanguageCommand = ReactiveCommand.Create<string>(SetLanguage);

        // Auto-switch tab when record selected
        this.WhenAnyValue(x => x.SelectedRecord)
            .Subscribe(record => 
            {
                UpdateSelectedRecordFields(record);
                if (record != null && SelectedTabIndex != 0)
                {
                    SelectedTabIndex = 0; // Switch to Editor
                }
            });
    }
    
    public bool InitializeService(string schemaDir, string dataDir, string resourceDir)
    {
        _dataDir = dataDir;
        _iconService.Initialize(resourceDir);
        return _tableService!.Initialize(schemaDir, dataDir);
    }

    private void UpdateSelectedRecordFields(TableRecord? record)
    {
        SelectedRecordFields.Clear();
        if (record == null || _currentSchema == null) return;

        foreach (var field in _currentSchema.Fields)
        {
            SelectedRecordFields.Add(new FieldViewModel(record, field, this));
        }
    }

    public void Dispose()
    {
        _tableService?.Dispose();
    }

    private Task OpenTableAsync(string tableName)
    {
        if (_tableService == null || string.IsNullOrEmpty(tableName))
            return Task.CompletedTask;

        try
        {
            StatusMessage = $"Opening {tableName}...";
            if (!_tableService.OpenTable(tableName))
            {
                StatusMessage = "Open failed: " + _tableService.GetLastError();
                return Task.CompletedTask;
            }

            CurrentTableName = tableName;
            _currentSchema = _tableService.GetSchema(tableName);
            IsTableOpen = true;
            Title = $"Table Editor - {CurrentTableName}";
            
            // Load Header Hex
            HeaderHexValue = _tableService.GetHeaderHex();
            
            // Populate Fields
            TableFields.Clear();
            if (_currentSchema != null)
            {
                foreach (var f in _currentSchema.Fields) TableFields.Add(f.Name);
            }
            
            var config = _configService.GetTableConfig(tableName);
            ConfigIdField = config.IdField;
            ConfigNameField = config.NameField;
            ConfigIconField = config.IconField ?? "";

            // Auto-detect fields if defaults are invalid or missing
            AutoDetectFields();

            RefreshRecords();
            StatusMessage = $"Loaded {RecordCount} records";
        }
        catch (Exception ex)
        {
            StatusMessage = $"Error: {ex.Message}";
        }

        return Task.CompletedTask;
    }

    private void AutoDetectFields()
    {
        if (_currentSchema == null) return;

        var fieldNames = _currentSchema.Fields.Select(f => f.Name).ToHashSet(StringComparer.OrdinalIgnoreCase);

        // 1. Validate/Detect Name Field
        // If current configured field doesn't exist, try to find a better one
        if (!fieldNames.Contains(ConfigNameField))
        {
            var nameCandidates = new[] { "wszNameText", "szNameText", "Name", "szName", "szNameText_Eng", "LocalName" };
            foreach (var candidate in nameCandidates)
            {
                if (fieldNames.Contains(candidate))
                {
                    ConfigNameField = candidate;
                    break;
                }
            }
        }

        // 2. Detect Icon Field if empty
        if (string.IsNullOrEmpty(ConfigIconField))
        {
            // Try to find a field with "icon" in it
            var iconField = _currentSchema.Fields.FirstOrDefault(f => 
                f.Name.Contains("icon", StringComparison.OrdinalIgnoreCase) && 
                (f.Type.Contains("string", StringComparison.OrdinalIgnoreCase) || 
                 f.Type.Contains("char", StringComparison.OrdinalIgnoreCase)));
            
            if (iconField != null)
            {
                ConfigIconField = iconField.Name;
            }
        }
    }
    
    private void ApplyConfig()
    {
        if (CurrentTableName == null) return;
        
        // Save config to file
        var config = _configService.GetTableConfig(CurrentTableName);
        config.IdField = ConfigIdField;
        config.NameField = ConfigNameField;
        config.IconField = ConfigIconField;
        _configService.Save();
        
        // Store current selection
        var selectedIndex = SelectedRecord?.Index;
        
        // Completely refresh records with new config - creates new TableRecord objects
        RefreshRecords();
        
        // Restore selection
        if (selectedIndex.HasValue)
        {
            SelectedRecord = _allRecords.FirstOrDefault(r => r.Index == selectedIndex.Value);
        }
        
        StatusMessage = "Configuration applied.";
    }

    private void SetLanguage(string lang)
    {
        IsEnglish = lang == "en";
        IsChinese = lang == "zh";
        LocalizationService.Instance.CurrentLanguage = lang;
        _configService.Config.Language = lang;
        _configService.Save();
    }

    private void SaveTable()
    {
        if (_tableService == null || CurrentTableName == null) return;

        // 计算变更
        var changes = CalculateChanges();
        string summary = changes.Count > 0 
            ? $"{changes.Count} change(s)" 
            : "No changes";

        string timestamp = DateTime.Now.ToString("yyyyMMdd_HHmmss");
        string backupPath = System.IO.Path.Combine("backups", $"{CurrentTableName}_{timestamp}.bak");
        
        System.IO.Directory.CreateDirectory("backups");
        
        if (_tableService.SaveTableAs(backupPath))
        {
             _historyService.AddEntry(CurrentTableName, backupPath, UpdateNote, summary, changes);
             this.RaisePropertyChanged(nameof(HistoryLog));
        }

        if (_tableService.SaveTable())
        {
            CreateSnapshot(); // 更新快照
            _deletedRecords.Clear(); // 清空删除记录
            StatusMessage = $"Saved successfully ({summary})";
            UpdateNote = ""; 
        }
        else
        {
            StatusMessage = "Save failed: " + _tableService.GetLastError();
        }
    }

    private async Task SaveTableAsAsync()
    {
        if (_tableService == null || SaveFileDialogAsync == null) return;
        
        string? path = await SaveFileDialogAsync("Save Table As...");
        if (!string.IsNullOrEmpty(path))
        {
            if (_tableService.SaveTableAs(path))
                StatusMessage = "Saved As successfully";
            else
                StatusMessage = "Save As failed: " + _tableService.GetLastError();
        }
    }
    
    private void RestoreBackup(string backupPath)
    {
        if (_tableService == null || CurrentTableName == null || _currentSchema == null) return;
        
        if (string.IsNullOrEmpty(backupPath) || !System.IO.File.Exists(backupPath))
        {
            StatusMessage = "Backup file not found: " + backupPath;
            return;
        }
        
        // 构建目标文件路径
        string targetPath = System.IO.Path.Combine(_dataDir, _currentSchema.BinaryFile);
        
        try
        {
            // 先关闭当前表
            _tableService.CloseTable();
            
            // 复制备份文件到目标位置
            if (_historyService.RestoreBackup(backupPath, targetPath))
            {
                // 重新打开表
                if (_tableService.OpenTable(CurrentTableName))
                {
                    RefreshRecords();
                    HeaderHexValue = _tableService.GetHeaderHex();
                    StatusMessage = $"Restored from backup: {System.IO.Path.GetFileName(backupPath)}";
                }
                else
                {
                    StatusMessage = "Restore succeeded but failed to reload: " + _tableService.GetLastError();
                }
            }
            else
            {
                StatusMessage = "Failed to restore backup file.";
                // 尝试重新打开原表
                _tableService.OpenTable(CurrentTableName);
            }
        }
        catch (Exception ex)
        {
            StatusMessage = "Restore error: " + ex.Message;
            // 尝试重新打开原表
            _tableService.OpenTable(CurrentTableName);
        }
    }

    private void RefreshRecords()
    {
        _allRecords.Clear();
        if (_tableService == null || _currentSchema == null) return;

        RecordCount = _tableService.GetRecordCount();
        var json = _tableService.GetRecordsJson();

        try
        {
            var records = JsonSerializer.Deserialize(json, AppJsonContext.Default.ListDictionaryStringJsonElement);
            if (records == null) return;

            for (int i = 0; i < records.Count; i++)
            {
                var record = new TableRecord(_currentSchema, i)
                {
                    IdField = ConfigIdField,
                    NameField = ConfigNameField,
                    IconField = ConfigIconField,
                    ExtraSearchField = ExtraSearchField,
                    IconLoader = _iconService.GetIcon
                };
                
                foreach (var kvp in records[i])
                {
                    object? value = kvp.Value.ValueKind switch
                    {
                        JsonValueKind.Number => kvp.Value.TryGetInt64(out var l) ? l : kvp.Value.GetDouble(),
                        JsonValueKind.String => kvp.Value.GetString(),
                        JsonValueKind.True => true,
                        JsonValueKind.False => false,
                        _ => kvp.Value.ToString()
                    };
                    record.SetValue(kvp.Key, value);
                }
                // Set callback after initial population to avoid redundant updates
                record.OnValueChanged = (idx, field, val) => _tableService?.SetFieldValue(idx, field, val);
                
                _allRecords.Add(record);
            }
            
            RefreshRecordsDisplay();
            CreateSnapshot(); // 保存原始数据快照用于 diff
        }
        catch (Exception ex)
        {
            StatusMessage = $"Parse error: {ex.Message}";
        }
    }

    private void CreateSnapshot()
    {
        _originalSnapshot.Clear();
        foreach (var record in _allRecords)
        {
            var snapshot = new Dictionary<string, string>();
            foreach (var field in _currentSchema?.Fields ?? new List<FieldInfo>())
            {
                snapshot[field.Name] = record.GetValue(field.Name)?.ToString() ?? "";
            }
            _originalSnapshot[record.Index] = snapshot;
        }
    }

    private List<FieldChange> CalculateChanges()
    {
        var changes = new List<FieldChange>();
        
        // 添加删除的记录
        changes.AddRange(_deletedRecords);
        
        foreach (var record in _allRecords)
        {
            var recordId = record.GetValue(record.IdField)?.ToString() ?? record.Index.ToString();
            
            if (!_originalSnapshot.TryGetValue(record.Index, out var original))
            {
                // 新增记录
                changes.Add(new FieldChange
                {
                    RecordIndex = record.Index,
                    RecordId = recordId,
                    FieldName = "*",
                    OldValue = "",
                    NewValue = record.DisplayTitle,
                    ChangeType = "Added"
                });
                continue;
            }

            foreach (var field in _currentSchema?.Fields ?? new List<FieldInfo>())
            {
                var currentValue = record.GetValue(field.Name)?.ToString() ?? "";
                var oldValue = original.GetValueOrDefault(field.Name, "");
                
                if (currentValue != oldValue)
                {
                    changes.Add(new FieldChange
                    {
                        RecordIndex = record.Index,
                        RecordId = recordId,
                        FieldName = field.Name,
                        OldValue = oldValue.Length > 50 ? oldValue.Substring(0, 50) + "..." : oldValue,
                        NewValue = currentValue.Length > 50 ? currentValue.Substring(0, 50) + "..." : currentValue,
                        ChangeType = "Modified"
                    });
                }
            }
        }
        
        return changes;
    }
    
    private void RefreshRecordsDisplay()
    {
        Records.Clear();
        if (string.IsNullOrEmpty(SearchKeyword))
        {
            foreach (var r in _allRecords) Records.Add(r);
        }
        else
        {
            foreach (var r in _allRecords.Where(r => r.Matches(SearchKeyword)))
            {
                Records.Add(r);
            }
        }
    }

    private void DuplicateRecord()
    {
        if (_tableService == null || SelectedRecord == null) return;
        int newIndex = _tableService.DuplicateRecord(SelectedRecord.Index);
        if (newIndex >= 0)
        {
            RefreshRecords();
            StatusMessage = $"Duplicated to #{newIndex}. Please set new ID.";
        }
    }

    private void DeleteRecord()
    {
        if (_tableService == null || SelectedRecord == null) return;
        
        // 记录删除的条目
        var recordId = SelectedRecord.GetValue(SelectedRecord.IdField)?.ToString() ?? SelectedRecord.Index.ToString();
        _deletedRecords.Add(new FieldChange
        {
            RecordIndex = SelectedRecord.Index,
            RecordId = recordId,
            FieldName = "*",
            OldValue = SelectedRecord.DisplayTitle,
            NewValue = "",
            ChangeType = "Deleted"
        });
        
        if (_tableService.DeleteRecord(SelectedRecord.Index))
        {
            RefreshRecords();
            StatusMessage = "Record deleted";
        }
    }

    private void Search()
    {
        foreach (var r in _allRecords) r.ExtraSearchField = ExtraSearchField;
        RefreshRecordsDisplay();
        StatusMessage = $"Found {Records.Count} records";
    }
}

public class FieldViewModel : ReactiveObject
{
    private readonly TableRecord _record;
    private readonly FieldInfo _fieldInfo;
    private readonly MainWindowViewModel _parent;

    public string Name => _fieldInfo.Name;
    public string DisplayName => string.IsNullOrEmpty(_fieldInfo.DisplayName) ? _fieldInfo.Name : _fieldInfo.DisplayName;
    
    public string Label => _parent.IsEnglishFieldNames ? Name : DisplayName;
    public string ToolTip => _parent.IsEnglishFieldNames ? DisplayName : Name;
    
    public string Type => _fieldInfo.Type;
    public bool IsReadOnly => _fieldInfo.IsReadOnly;
    public bool IsBoolean => Type == "bool";

    public object? Value
    {
        get => _record.GetValue(Name);
        set
        {
            if (!Equals(_record.GetValue(Name), value))
            {
                _record.SetValue(Name, value);
                this.RaisePropertyChanged();
            }
        }
    }

    public FieldViewModel(TableRecord record, FieldInfo fieldInfo, MainWindowViewModel parent)
    {
        _record = record;
        _fieldInfo = fieldInfo;
        _parent = parent;
        
        _parent.WhenAnyValue(x => x.IsEnglishFieldNames)
               .Subscribe(_ => 
               {
                   this.RaisePropertyChanged(nameof(Label));
                   this.RaisePropertyChanged(nameof(ToolTip));
               });
    }
}
