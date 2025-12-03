using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Runtime.CompilerServices;

namespace BinTable.UI.Services;

public class LocalizationService : INotifyPropertyChanged
{
    private static LocalizationService? _instance;
    public static LocalizationService Instance => _instance ??= new LocalizationService();

    public event PropertyChangedEventHandler? PropertyChanged;

    private string _currentLanguage = "en";
    public string CurrentLanguage
    {
        get => _currentLanguage;
        set
        {
            if (_currentLanguage != value)
            {
                _currentLanguage = value;
                OnPropertyChanged();
                OnPropertyChanged(nameof(Strings));
            }
        }
    }

    public LocalizedStrings Strings => CurrentLanguage == "zh" ? _zhStrings : _enStrings;

    private readonly LocalizedStrings _enStrings = new()
    {
        // App
        AppTitle = "Table Editor",
        Ready = "Ready",
        
        // Menu
        File = "File",
        Exit = "Exit",
        Settings = "Settings",
        Language = "Language",
        English = "English",
        Chinese = "中文",
        Theme = "Theme",
        
        // Table Selection
        SelectTable = "Select Table",
        AvailableTables = "Available Tables",
        OpenEditor = "Open Editor >",
        Cancel = "Cancel",
        BinTableEnv = "BinTable Environment",
        Schemas = "Schemas:",
        Data = "Data:",
        Resources = "Resources:",
        InitRefresh = "Initialize / Refresh",
        FoundTables = "Found {0} tables.",
        FileActions = "File Actions",
        TableDisplayConfig = "Table Display Configuration",
        ShowHexEditor = "Show Header Hex Editor",
        AddRecordDup = "Add Record (Duplicate Selected)",
        SelectExtraField = "Select extra field to search...",
        
        // Editor Tab
        Editor = "Editor",
        Search = "Search",
        SearchPlaceholder = "Search by ID, Name...",
        Refresh = "Refresh",
        AddRecord = "Add",
        DeleteRecord = "Delete",
        RecordDetails = "Record Details",
        
        // Versions Tab
        Versions = "Versions",
        UpdateNote = "Update Note (Commit Message)",
        UpdateNoteHint = "This note will be saved with the history when you Save the file.",
        UpdateNotePlaceholder = "Describe your changes here...",
        VersionHistory = "Version History",
        VersionHistoryHint = "Click 'View' to see detailed changes, 'Restore' to revert to that version",
        Time = "Time",
        Note = "Note",
        Summary = "Summary",
        Actions = "Actions",
        View = "View",
        Restore = "Restore",
        
        // Tools Tab
        Tools = "Tools",
        FieldConfiguration = "Field Configuration",
        IdField = "ID Field",
        NameField = "Name Field",
        IconField = "Icon Field",
        ExtraSearchField = "Extra Search Field",
        ApplyConfig = "Apply Configuration",
        HeaderSettings = "Header Settings",
        HeaderHex = "Header Hex",
        
        // Actions
        Save = "Save",
        SaveAs = "Save As...",
        Close = "Close",
        
        // Change Details
        ChangeDetails = "Change Details",
        ChangesFrom = "Changes from",
        Type = "Type",
        RecordId = "Record ID",
        Field = "Field",
        OldValue = "Old Value",
        NewValue = "New Value",
        
        // Messages
        LoadedRecords = "Loaded {0} records",
        SavedSuccessfully = "Saved successfully ({0})",
        SaveFailed = "Save failed: {0}",
        RecordDeleted = "Record deleted",
        ConfigApplied = "Configuration applied.",
        BackupNotFound = "Backup file not found: {0}",
        RestoredFrom = "Restored from backup: {0}",
        RestoreFailed = "Failed to restore backup file.",
        FoundRecords = "Found {0} records",
    };

    private readonly LocalizedStrings _zhStrings = new()
    {
        // App
        AppTitle = "表格编辑器",
        Ready = "就绪",
        
        // Menu
        File = "文件",
        Exit = "退出",
        Settings = "设置",
        Language = "语言",
        English = "English",
        Chinese = "中文",
        Theme = "主题",
        
        // Table Selection
        SelectTable = "选择表格",
        AvailableTables = "可用表格",
        OpenEditor = "打开编辑器 >",
        Cancel = "取消",
        BinTableEnv = "BinTable 环境",
        Schemas = "结构:",
        Data = "数据:",
        Resources = "资源:",
        InitRefresh = "初始化 / 刷新",
        FoundTables = "找到 {0} 个表格。",
        FileActions = "文件操作",
        TableDisplayConfig = "表格显示配置",
        ShowHexEditor = "显示头部十六进制编辑器",
        AddRecordDup = "添加记录（复制选中）",
        SelectExtraField = "选择额外搜索字段...",
        
        // Editor Tab
        Editor = "编辑器",
        Search = "搜索",
        SearchPlaceholder = "按 ID、名称搜索...",
        Refresh = "刷新",
        AddRecord = "添加",
        DeleteRecord = "删除",
        RecordDetails = "记录详情",
        
        // Versions Tab
        Versions = "版本",
        UpdateNote = "更新说明（提交信息）",
        UpdateNoteHint = "保存文件时，此说明将与历史记录一起保存。",
        UpdateNotePlaceholder = "在此描述您的更改...",
        VersionHistory = "版本历史",
        VersionHistoryHint = "点击'查看'查看详细更改，点击'恢复'恢复到该版本",
        Time = "时间",
        Note = "说明",
        Summary = "摘要",
        Actions = "操作",
        View = "查看",
        Restore = "恢复",
        
        // Tools Tab
        Tools = "工具",
        FieldConfiguration = "字段配置",
        IdField = "ID 字段",
        NameField = "名称字段",
        IconField = "图标字段",
        ExtraSearchField = "额外搜索字段",
        ApplyConfig = "应用配置",
        HeaderSettings = "头部设置",
        HeaderHex = "头部十六进制",
        
        // Actions
        Save = "保存",
        SaveAs = "另存为...",
        Close = "关闭",
        
        // Change Details
        ChangeDetails = "更改详情",
        ChangesFrom = "更改自",
        Type = "类型",
        RecordId = "记录 ID",
        Field = "字段",
        OldValue = "旧值",
        NewValue = "新值",
        
        // Messages
        LoadedRecords = "已加载 {0} 条记录",
        SavedSuccessfully = "保存成功（{0}）",
        SaveFailed = "保存失败：{0}",
        RecordDeleted = "记录已删除",
        ConfigApplied = "配置已应用。",
        BackupNotFound = "备份文件未找到：{0}",
        RestoredFrom = "已从备份恢复：{0}",
        RestoreFailed = "恢复备份文件失败。",
        FoundRecords = "找到 {0} 条记录",
    };

    private void OnPropertyChanged([CallerMemberName] string? propertyName = null)
    {
        PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(propertyName));
    }
}

public class LocalizedStrings
{
    // App
    public string AppTitle { get; set; } = "";
    public string Ready { get; set; } = "";
    
    // Menu
    public string File { get; set; } = "";
    public string Exit { get; set; } = "";
    public string Settings { get; set; } = "";
    public string Language { get; set; } = "";
    public string English { get; set; } = "";
    public string Chinese { get; set; } = "";
    public string Theme { get; set; } = "";
    
    // Table Selection
    public string SelectTable { get; set; } = "";
    public string AvailableTables { get; set; } = "";
    public string OpenEditor { get; set; } = "";
    public string Cancel { get; set; } = "";
    public string BinTableEnv { get; set; } = "";
    public string Schemas { get; set; } = "";
    public string Data { get; set; } = "";
    public string Resources { get; set; } = "";
    public string InitRefresh { get; set; } = "";
    public string FoundTables { get; set; } = "";
    public string FileActions { get; set; } = "";
    public string TableDisplayConfig { get; set; } = "";
    public string ShowHexEditor { get; set; } = "";
    public string AddRecordDup { get; set; } = "";
    public string SelectExtraField { get; set; } = "";
    
    // Editor Tab
    public string Editor { get; set; } = "";
    public string Search { get; set; } = "";
    public string SearchPlaceholder { get; set; } = "";
    public string Refresh { get; set; } = "";
    public string AddRecord { get; set; } = "";
    public string DeleteRecord { get; set; } = "";
    public string RecordDetails { get; set; } = "";
    
    // Versions Tab
    public string Versions { get; set; } = "";
    public string UpdateNote { get; set; } = "";
    public string UpdateNoteHint { get; set; } = "";
    public string UpdateNotePlaceholder { get; set; } = "";
    public string VersionHistory { get; set; } = "";
    public string VersionHistoryHint { get; set; } = "";
    public string Time { get; set; } = "";
    public string Note { get; set; } = "";
    public string Summary { get; set; } = "";
    public string Actions { get; set; } = "";
    public string View { get; set; } = "";
    public string Restore { get; set; } = "";
    
    // Tools Tab
    public string Tools { get; set; } = "";
    public string FieldConfiguration { get; set; } = "";
    public string IdField { get; set; } = "";
    public string NameField { get; set; } = "";
    public string IconField { get; set; } = "";
    public string ExtraSearchField { get; set; } = "";
    public string ApplyConfig { get; set; } = "";
    public string HeaderSettings { get; set; } = "";
    public string HeaderHex { get; set; } = "";
    
    // Actions
    public string Save { get; set; } = "";
    public string SaveAs { get; set; } = "";
    public string Close { get; set; } = "";
    
    // Change Details
    public string ChangeDetails { get; set; } = "";
    public string ChangesFrom { get; set; } = "";
    public string Type { get; set; } = "";
    public string RecordId { get; set; } = "";
    public string Field { get; set; } = "";
    public string OldValue { get; set; } = "";
    public string NewValue { get; set; } = "";
    
    // Messages
    public string LoadedRecords { get; set; } = "";
    public string SavedSuccessfully { get; set; } = "";
    public string SaveFailed { get; set; } = "";
    public string RecordDeleted { get; set; } = "";
    public string ConfigApplied { get; set; } = "";
    public string BackupNotFound { get; set; } = "";
    public string RestoredFrom { get; set; } = "";
    public string RestoreFailed { get; set; } = "";
    public string FoundRecords { get; set; } = "";
}
