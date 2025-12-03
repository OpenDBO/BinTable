using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Threading.Tasks;
using Avalonia.Media.Imaging;

namespace BinTable.UI.Services;

public class IconService
{
    private readonly Dictionary<string, string> _iconPaths = new(StringComparer.OrdinalIgnoreCase);
    private readonly Dictionary<string, Bitmap> _iconCache = new();
    private string _resourceDir = "";

    public void Initialize(string resourceDir)
    {
        _resourceDir = resourceDir;
        _iconPaths.Clear();
        _iconCache.Clear();

        if (Directory.Exists(_resourceDir))
        {
            Task.Run(() => ScanDirectory(_resourceDir));
        }
    }

    private void ScanDirectory(string dir)
    {
        try
        {
            var files = Directory.EnumerateFiles(dir, "*.*", SearchOption.AllDirectories)
                .Where(s => s.EndsWith(".png", StringComparison.OrdinalIgnoreCase) || 
                            s.EndsWith(".jpg", StringComparison.OrdinalIgnoreCase) ||
                            s.EndsWith(".ico", StringComparison.OrdinalIgnoreCase));

            foreach (var file in files)
            {
                var name = Path.GetFileNameWithoutExtension(file);
                if (!_iconPaths.ContainsKey(name))
                {
                    _iconPaths[name] = file;
                }
            }
        }
        catch (Exception)
        {
            // Ignore access errors
        }
    }

    public Bitmap? GetIcon(string iconName)
    {
        if (string.IsNullOrEmpty(iconName)) return null;

        // Strip extension if present in the data
        var key = Path.GetFileNameWithoutExtension(iconName);

        if (_iconCache.TryGetValue(key, out var cached)) return cached;
        
        if (_iconPaths.TryGetValue(key, out var path))
        {
            try
            {
                var bitmap = new Bitmap(path);
                _iconCache[key] = bitmap;
                return bitmap;
            }
            catch
            {
                return null;
            }
        }

        return null;
    }
}
