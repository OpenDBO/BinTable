using System.Collections.Generic;
using Avalonia.Controls;
using Avalonia.Interactivity;
using BinTable.UI.Services;

namespace BinTable.UI.Views;

public partial class ChangeDetailsWindow : Window
{
    public ChangeDetailsWindow()
    {
        InitializeComponent();
    }

    public ChangeDetailsWindow(ChangeLogEntry entry) : this()
    {
        DataContext = new ChangeDetailsViewModel(entry);
    }

    private void CloseButton_Click(object? sender, RoutedEventArgs e)
    {
        Close();
    }
}

public class ChangeDetailsViewModel
{
    public string Title { get; }
    public string Summary { get; }
    public List<FieldChange> Changes { get; }

    public ChangeDetailsViewModel(ChangeLogEntry entry)
    {
        Title = $"Changes from {entry.Timestamp:yyyy-MM-dd HH:mm:ss}";
        Summary = string.IsNullOrEmpty(entry.UserNote) 
            ? entry.ActionSummary 
            : $"{entry.UserNote} - {entry.ActionSummary}";
        Changes = entry.Changes;
    }
}
