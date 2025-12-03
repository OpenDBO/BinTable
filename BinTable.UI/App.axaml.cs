using System;
using System.Reactive.Linq;
using Avalonia;
using Avalonia.Controls;
using Avalonia.Controls.ApplicationLifetimes;
using Avalonia.Markup.Xaml;
using BinTable.UI.ViewModels;
using BinTable.UI.Views;
using ReactiveUI;

namespace BinTable.UI;

public partial class App : Application
{
    public override void Initialize()
    {
        AvaloniaXamlLoader.Load(this);
    }

    public override void OnFrameworkInitializationCompleted()
    {
        if (ApplicationLifetime is IClassicDesktopStyleApplicationLifetime desktop)
        {
            // 1. 创建选择器 VM 和 Window
            var selectorVm = new TableSelectionViewModel();
            var selectorWin = new TableSelectionWindow
            {
                DataContext = selectorVm
            };

            // 2. 创建编辑器 Window (初始隐藏，或者等选中后再创建)
            // 为了简单，我们让 SelectionWindow 作为主窗口启动
            desktop.MainWindow = selectorWin;

            // 3. 订阅选择事件
            selectorVm.OnTableSelected = (tableName) =>
            {
                // 创建编辑器窗口
                var editorVm = new MainWindowViewModel();
                
                // 传递初始化信息 (Include ResourceDir)
                editorVm.InitializeService(selectorVm.SchemaDir, selectorVm.DataDir, selectorVm.ResourceDir);
                
                // 先创建窗口并设置 DataContext
                var editorWin = new MainWindow
                {
                    DataContext = editorVm
                };
                
                // 同步执行打开表格命令，确保在UI线程上显示窗口
                editorVm.OpenTableCommand.Execute(tableName)
                    .ObserveOn(RxApp.MainThreadScheduler)
                    .Subscribe(
                        _ => { }, 
                        ex => 
                        { 
                            // 发生错误时仍然显示窗口（会显示错误信息）
                            editorWin.Show();
                        }, 
                        () =>
                        {
                            // 数据加载完成后显示窗口
                            editorWin.Show();
                        });
            };
        }

        base.OnFrameworkInitializationCompleted();
    }
}
