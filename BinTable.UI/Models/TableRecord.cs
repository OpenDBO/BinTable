using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Runtime.CompilerServices;
using Avalonia.Media.Imaging;

namespace BinTable.UI.Models;

/// <summary>
/// 表格记录 - 动态属性支持
/// </summary>
public class TableRecord : INotifyPropertyChanged
{
    private readonly Dictionary<string, object?> _values = new();
    private readonly TableSchemaInfo _schema;

    public int Index { get; set; }

    // Configurable fields
    private string _idField = "tblidx";
    private string _nameField = "szName";
    private string? _iconField;

    public string IdField 
    { 
        get => _idField; 
        set 
        { 
            if (_idField != value)
            {
                _idField = value;
                OnPropertyChanged();
                OnPropertyChanged(nameof(DisplayTitle));
            }
        } 
    }
    
    public string NameField 
    { 
        get => _nameField; 
        set 
        { 
            if (_nameField != value)
            {
                _nameField = value;
                OnPropertyChanged();
                OnPropertyChanged(nameof(DisplayTitle));
            }
        } 
    }
    
    public string? IconField 
    { 
        get => _iconField; 
        set 
        { 
            if (_iconField != value)
            {
                _iconField = value;
                OnPropertyChanged();
                OnPropertyChanged(nameof(Icon));
            }
        } 
    }
    
    // New: Custom Search Field
    public string? ExtraSearchField { get; set; }
    
    public Func<string, Bitmap?>? IconLoader { get; set; }
    public Action<int, string, string>? OnValueChanged { get; set; }

    public event PropertyChangedEventHandler? PropertyChanged;

    public TableRecord(TableSchemaInfo schema, int index)
    {
        _schema = schema;
        Index = index;
    }

    public object? GetValue(string fieldName)
    {
        return _values.TryGetValue(fieldName, out var value) ? value : null;
    }

    public void SetValue(string fieldName, object? value)
    {
        if (_values.TryGetValue(fieldName, out var oldValue) && Equals(oldValue, value))
            return;

        _values[fieldName] = value;
        OnValueChanged?.Invoke(Index, fieldName, value?.ToString() ?? "");
        OnPropertyChanged(fieldName);
        
        if (fieldName == IdField || fieldName == NameField)
            OnPropertyChanged(nameof(DisplayTitle));
        
        if (fieldName == IconField)
            OnPropertyChanged(nameof(Icon));
    }

    public object? this[string fieldName]
    {
        get => GetValue(fieldName);
        set => SetValue(fieldName, value);
    }

    public string DisplayTitle
    {
        get
        {
            var id = GetValue(IdField)?.ToString() ?? Index.ToString();
            var name = GetValue(NameField)?.ToString() ?? "";
            return string.IsNullOrEmpty(name) ? $"[{id}]" : $"[{id}] {name}";
        }
    }

    public Bitmap? Icon
    {
        get
        {
            if (string.IsNullOrEmpty(IconField) || IconLoader == null) return null;
            var iconName = GetValue(IconField)?.ToString();
            return IconLoader(iconName ?? "");
        }
    }

    public bool Matches(string keyword)
    {
        if (string.IsNullOrWhiteSpace(keyword)) return true;
        
        // 1. Match ID (tblidx)
        var idVal = GetValue(IdField)?.ToString();
        if (idVal != null && idVal.Contains(keyword, StringComparison.OrdinalIgnoreCase)) 
            return true;

        // 2. Match Extra Field if defined
        if (!string.IsNullOrEmpty(ExtraSearchField))
        {
            var extraVal = GetValue(ExtraSearchField)?.ToString();
            if (extraVal != null && extraVal.Contains(keyword, StringComparison.OrdinalIgnoreCase))
                return true;
        }

        return false;
    }

    protected virtual void OnPropertyChanged([CallerMemberName] string? propertyName = null)
    {
        PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(propertyName));
    }
}
