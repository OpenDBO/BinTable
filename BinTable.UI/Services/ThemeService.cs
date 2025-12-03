using System;
using System.ComponentModel;
using System.Runtime.CompilerServices;
using Avalonia;
using Avalonia.Styling;

namespace BinTable.UI.Services;

public class ThemeService : INotifyPropertyChanged
{
    private static ThemeService? _instance;
    public static ThemeService Instance => _instance ??= new ThemeService();

    public event PropertyChangedEventHandler? PropertyChanged;

    private string _currentTheme = "Dark";
    
    public string CurrentTheme
    {
        get => _currentTheme;
        set
        {
            if (_currentTheme != value)
            {
                _currentTheme = value;
                ApplyTheme(value);
                OnPropertyChanged();
            }
        }
    }

    public string[] AvailableThemes => new[] { "Light", "Dark" };

    public void ApplyTheme(string themeName)
    {
        if (Application.Current == null) return;
        Application.Current.RequestedThemeVariant = themeName == "Light" ? ThemeVariant.Light : ThemeVariant.Dark;
    }

    public void Initialize(string themeName)
    {
        _currentTheme = themeName;
        ApplyTheme(themeName);
    }

    private void OnPropertyChanged([CallerMemberName] string? propertyName = null)
    {
        PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(propertyName));
    }
}
