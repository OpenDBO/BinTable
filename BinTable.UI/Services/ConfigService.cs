using System;
using System.Collections.Generic;
using System.IO;
using System.Text.Json;

namespace BinTable.UI.Services;

public class TableConfig
{
    public string IdField { get; set; } = "tblidx";
    public string NameField { get; set; } = "szName";
    public string? IconField { get; set; }
}

public class AppConfig
{
    public string SchemaDir { get; set; } = "schemas";
    public string DataDir { get; set; } = "data/rdf";
    public string ResourceDir { get; set; } = "texture";
    
    // Tool Settings
    public bool ShowSkipBytes { get; set; } = false;
    
    // Language: "en" or "zh"
    public string Language { get; set; } = "en";
    
    // Theme: "Light", "Dark", "Aquatic", "Desert", "Dusk", "NightSky"
    public string Theme { get; set; } = "Dark";

    // Table Name -> Config
    public Dictionary<string, TableConfig> TableConfigs { get; set; } = new();
}

public class ConfigService
{
    private const string ConfigFile = "config.json";
    
    // 单例模式：确保所有编辑器窗口共享同一个配置实例
    private static readonly Lazy<ConfigService> _instance = new(() => new ConfigService());
    public static ConfigService Instance => _instance.Value;
    
    public AppConfig Config { get; private set; }

    public ConfigService()
    {
        Config = new AppConfig();
        Load();
    }

    public void Load()
    {
        if (File.Exists(ConfigFile))
        {
            try
            {
                var json = File.ReadAllText(ConfigFile);
                Config = JsonSerializer.Deserialize(json, AppJsonContext.Default.AppConfig) ?? new AppConfig();
            }
            catch
            {
                Config = new AppConfig();
            }
        }
        else
        {
            Config = new AppConfig();
            Save();
        }
    }

    public void Save()
    {
        try
        {
            var json = JsonSerializer.Serialize(Config, AppJsonContext.Default.AppConfig);
            File.WriteAllText(ConfigFile, json);
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Failed to save config: {ex.Message}");
        }
    }

    public TableConfig GetTableConfig(string tableName)
    {
        if (Config.TableConfigs.TryGetValue(tableName, out var config))
        {
            return config;
        }
        
        // Default config
        var newConfig = new TableConfig();
        Config.TableConfigs[tableName] = newConfig;
        Save();
        return newConfig;
    }
}
