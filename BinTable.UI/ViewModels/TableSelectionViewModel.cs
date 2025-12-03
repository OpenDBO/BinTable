using System;
using System.Collections.ObjectModel;
using System.Linq;
using System.Reactive;
using System.Reactive.Linq;
using System.Threading.Tasks;
using DynamicData;
using DynamicData.Binding;
using ReactiveUI;
using ReactiveUI.Fody.Helpers;
using BinTable.UI.Services;

namespace BinTable.UI.ViewModels;

public class TableSelectionViewModel : ViewModelBase
{
    private readonly TableService _tableService;
    private readonly ConfigService _configService;

    [Reactive] public string SchemaDir { get; set; } = "schemas";
    [Reactive] public string DataDir { get; set; } = "data/rdf";
    [Reactive] public string ResourceDir { get; set; } = "texture";
    [Reactive] public string StatusMessage { get; set; } = "Ready";
    
    // Language
    [Reactive] public bool IsEnglish { get; set; } = true;
    [Reactive] public bool IsChinese { get; set; } = false;
    
    // Theme
    [Reactive] public string SelectedTheme { get; set; } = "Dark";
    public string[] AvailableThemes => ThemeService.Instance.AvailableThemes;
    
    // Schema 列表
    public ObservableCollection<string> SchemaNames { get; } = new();
    
    // Table filter
    [Reactive] public string TableFilter { get; set; } = "";
    public ObservableCollection<string> FilteredSchemaNames { get; } = new();
    
    [Reactive] public string? SelectedSchema { get; set; }

    public ReactiveCommand<Unit, Unit> InitializeCommand { get; }
    public ReactiveCommand<Unit, string?> OpenEditorCommand { get; }
    public ReactiveCommand<Unit, Unit> BrowseSchemaDirCommand { get; }
    public ReactiveCommand<Unit, Unit> BrowseDataDirCommand { get; }
    public ReactiveCommand<Unit, Unit> BrowseResourceDirCommand { get; }
    public ReactiveCommand<string, Unit> SetLanguageCommand { get; }

    // UI回调
    public Func<string, Task<string?>>? BrowseFolderAsync { get; set; }
    public Action<string>? OnTableSelected { get; set; }

    public TableSelectionViewModel()
    {
        _tableService = new TableService(); 
        _configService = ConfigService.Instance;

        // Load paths from config
        SchemaDir = _configService.Config.SchemaDir;
        DataDir = _configService.Config.DataDir;
        ResourceDir = _configService.Config.ResourceDir;
        
        // Load language from config
        var lang = _configService.Config.Language;
        IsEnglish = lang == "en";
        IsChinese = lang == "zh";
        LocalizationService.Instance.CurrentLanguage = lang;
        
        // Load theme from config
        SelectedTheme = _configService.Config.Theme;
        ThemeService.Instance.Initialize(SelectedTheme);
        
        // Watch theme changes
        this.WhenAnyValue(x => x.SelectedTheme)
            .Subscribe(theme => {
                ThemeService.Instance.CurrentTheme = theme;
                _configService.Config.Theme = theme;
                _configService.Save();
            });
        
        // Watch filter changes
        this.WhenAnyValue(x => x.TableFilter)
            .Throttle(TimeSpan.FromMilliseconds(200))
            .ObserveOn(RxApp.MainThreadScheduler)
            .Subscribe(_ => UpdateFilteredList());

        InitializeCommand = ReactiveCommand.CreateFromTask(InitializeAsync);
        SetLanguageCommand = ReactiveCommand.Create<string>(SetLanguage);
        
        OpenEditorCommand = ReactiveCommand.Create(() => 
        {
            // Save paths before opening
            _configService.Config.SchemaDir = SchemaDir;
            _configService.Config.DataDir = DataDir;
            _configService.Config.ResourceDir = ResourceDir;
            _configService.Save();

            if (!string.IsNullOrEmpty(SelectedSchema))
            {
                OnTableSelected?.Invoke(SelectedSchema);
            }
            return SelectedSchema;
        }, this.WhenAnyValue(x => x.SelectedSchema, s => !string.IsNullOrEmpty(s)));

        BrowseSchemaDirCommand = ReactiveCommand.CreateFromTask(async () => 
        {
            if (BrowseFolderAsync != null)
            {
                var path = await BrowseFolderAsync("Select Schema Directory");
                if (path != null) SchemaDir = path;
            }
        });

        BrowseDataDirCommand = ReactiveCommand.CreateFromTask(async () => 
        {
            if (BrowseFolderAsync != null)
            {
                var path = await BrowseFolderAsync("Select Data Directory");
                if (path != null) DataDir = path;
            }
        });
        
        BrowseResourceDirCommand = ReactiveCommand.CreateFromTask(async () => 
        {
            if (BrowseFolderAsync != null)
            {
                var path = await BrowseFolderAsync("Select Resource Directory");
                if (path != null) ResourceDir = path;
            }
        });
    }

    private Task InitializeAsync()
    {
        try
        {
            StatusMessage = "Scanning schemas...";
            if (_tableService.Initialize(SchemaDir, DataDir))
            {
                SchemaNames.Clear();
                foreach (var name in _tableService.GetSchemaNames())
                {
                    SchemaNames.Add(name);
                }
                UpdateFilteredList();
                StatusMessage = $"Found {SchemaNames.Count} tables.";
            }
            else
            {
                StatusMessage = "Failed: " + _tableService.GetLastError();
            }
        }
        catch (Exception ex)
        {
            StatusMessage = "Error: " + ex.Message;
        }
        return Task.CompletedTask;
    }

    private void UpdateFilteredList()
    {
        FilteredSchemaNames.Clear();
        var filter = TableFilter?.Trim() ?? "";
        var filtered = string.IsNullOrEmpty(filter) 
            ? SchemaNames 
            : SchemaNames.Where(n => n.Contains(filter, StringComparison.OrdinalIgnoreCase));
        foreach (var name in filtered)
        {
            FilteredSchemaNames.Add(name);
        }
    }

    private void SetLanguage(string lang)
    {
        IsEnglish = lang == "en";
        IsChinese = lang == "zh";
        LocalizationService.Instance.CurrentLanguage = lang;
        _configService.Config.Language = lang;
        _configService.Save();
    }
}