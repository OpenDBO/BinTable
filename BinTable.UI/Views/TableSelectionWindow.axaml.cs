using System;
using System.Threading.Tasks;
using Avalonia;
using Avalonia.Controls;
using Avalonia.Input;
using Avalonia.Interactivity;
using Avalonia.Platform.Storage;
using BinTable.UI.ViewModels;

namespace BinTable.UI.Views;

public partial class TableSelectionWindow : Window
{
    public TableSelectionWindow()
    {
        InitializeComponent();
        
        // 设置 DataContext 相关的回调
        DataContextChanged += (s, e) =>
        {
            if (DataContext is TableSelectionViewModel vm)
            {
                vm.BrowseFolderAsync = BrowseFolderAsync;
            }
        };
    }

    protected override void OnAttachedToVisualTree(VisualTreeAttachmentEventArgs e)
    {
        base.OnAttachedToVisualTree(e);
    }
    
    private async Task<string?> BrowseFolderAsync(string title)
    {
        var folders = await StorageProvider.OpenFolderPickerAsync(new FolderPickerOpenOptions
        {
            Title = title,
            AllowMultiple = false
        });

        return folders.Count > 0 ? folders[0].Path.LocalPath : null;
    }

    private void TableListBox_DoubleTapped(object? sender, TappedEventArgs e)
    {
        if (DataContext is TableSelectionViewModel vm && !string.IsNullOrEmpty(vm.SelectedSchema))
        {
            vm.OpenEditorCommand.Execute().Subscribe();
        }
    }

    private void TitleBar_PointerPressed(object? sender, PointerPressedEventArgs e)
    {
        if (e.GetCurrentPoint(this).Properties.IsLeftButtonPressed)
        {
            BeginMoveDrag(e);
        }
    }
}
