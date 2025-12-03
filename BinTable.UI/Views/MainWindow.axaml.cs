using System;
using System.Threading.Tasks;
using Avalonia.Controls;
using Avalonia.Input;
using Avalonia.Interactivity;
using Avalonia.Platform.Storage;
using BinTable.UI.Services;
using BinTable.UI.ViewModels;

namespace BinTable.UI.Views;

public partial class MainWindow : Window
{
    public MainWindow()
    {
        InitializeComponent();
        
        DataContextChanged += (s, e) =>
        {
            if (DataContext is MainWindowViewModel vm)
            {
                vm.SaveFileDialogAsync = SaveFileDialogAsync;
                vm.ShowChangeDetailsWindow = ShowChangeDetails;
            }
        };
        
        // 窗口关闭时释放资源
        Closed += OnWindowClosed;
    }
    
    private void OnWindowClosed(object? sender, EventArgs e)
    {
        // 释放 ViewModel 资源（包括 TableService）
        if (DataContext is MainWindowViewModel vm)
        {
            vm.Dispose();
        }
    }

    private void ShowChangeDetails(ChangeLogEntry entry)
    {
        var window = new ChangeDetailsWindow(entry);
        window.ShowDialog(this);
    }

    private async Task<string?> SaveFileDialogAsync(string title)
    {
        var file = await StorageProvider.SaveFilePickerAsync(new FilePickerSaveOptions
        {
            Title = title,
            DefaultExtension = "bin", // Assuming default extension
            ShowOverwritePrompt = true
        });

        return file?.Path.LocalPath;
    }

    private void OnExitClick(object? sender, RoutedEventArgs e)
    {
        Close();
    }

    private void TitleBar_PointerPressed(object? sender, PointerPressedEventArgs e)
    {
        if (e.GetCurrentPoint(this).Properties.IsLeftButtonPressed)
        {
            BeginMoveDrag(e);
        }
    }
}
