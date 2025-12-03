<div align="center">

# BinTable

**Modern Game Data Table Editor**

*Separated architecture with C++ Backend + Avalonia UI*

[![.NET](https://img.shields.io/badge/.NET-8.0-purple.svg)](https://dotnet.microsoft.com/)
[![Avalonia](https://img.shields.io/badge/Avalonia-11.3-blue.svg)](https://avaloniaui.net/)
[![C++](https://img.shields.io/badge/C++-17-orange.svg)](https://isocpp.org/)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

[中文](README.md) | English

</div>

---

## Screenshots

| Table Selection | Table Editor |
|:---:|:---:|
| ![Table Selection](png/Select_Table_ui.png) | ![Table Editor](png/Table_Editor_ui.png) |

## Features

- **Binary Table Parsing**: Read/write binary data files with custom Schema definitions
- **Modern UI**: Cross-platform Avalonia-based interface with Light/Dark theme switching
- **Multi-language Support**: Built-in Chinese/English interface switching
- **Version Control**: Auto backup, change tracking, history version restore
- **Icon Display**: Support record icon preview (auto-match from resource directory)
- **Flexible Configuration**: Configurable ID/Name/Icon fields, extra search field support
- **Header Editor**: Hexadecimal header data viewing and editing
- **Record Management**: Add, duplicate, delete records

## Architecture

### Decoupled Design
- **C++ Core Engine**: Focuses on data processing and binary parsing
- **Avalonia UI**: Modern cross-platform interface
- **Schema Driven**: JSON Schema defines table structure with runtime reflection

### Tech Stack
| Component | Technology |
|-----------|------------|
| Backend | C++17 + nlohmann/json |
| Frontend | C# + Avalonia 11 + Semi.Avalonia |
| Architecture | MVVM + ReactiveUI |
| Platform | Windows / Linux / macOS |

## Project Structure

```
BinTable/
├── BinTable.Core/          # C++ Backend (DLL)
│   ├── include/BinTable/   # Headers
│   │   ├── Api.h           # C API Export Interface
│   │   ├── Schema.h        # Schema Parsing
│   │   ├── Table.h         # Table Data Container
│   │   ├── TableEngine.h   # Table Engine
│   │   └── Types.h         # Type Definitions
│   ├── src/                # Source Files
│   ├── third_party/        # Third-party Libraries (nlohmann/json)
│   ├── test/               # Test Programs
│   └── CMakeLists.txt      # CMake Configuration
│
├── BinTable.UI/            # C# Frontend (Avalonia)
│   ├── Views/              # XAML Views
│   ├── ViewModels/         # MVVM ViewModels
│   ├── Services/           # Business Services
│   │   ├── ConfigService       # Configuration Management
│   │   ├── HistoryService      # Version History
│   │   ├── IconService         # Icon Loading
│   │   ├── LocalizationService # Localization
│   │   ├── TableService        # Table Service
│   │   └── ThemeService        # Theme Switching
│   ├── Interop/            # P/Invoke Declarations
│   ├── Models/             # Data Models
│   └── BinTable.UI.csproj
│
├── schemas/                # Schema Definition Files
├── data/rdf/               # Data File Directory
├── png/                    # Screenshot Resources
└── README.md
```

## Quick Start

### 1. Build C++ Backend

```bash
cd BinTable.Core
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

Generates `BinTable.Core.dll`

### 2. Add Dependencies

Download [json.hpp](https://github.com/nlohmann/json/releases) to `BinTable.Core/third_party/nlohmann/`

### 3. Run C# Frontend

```bash
cd BinTable.UI
dotnet restore
dotnet run
```

> **Note**: You need to copy `BinTable.Core.dll` to the output directory

### 4. Publish Standalone Executable

```bash
cd BinTable.UI
dotnet publish -c Release
```

## Schema Format

Schema uses JSON to define table structure:

```json
{
  "name": "WorldTable",
  "displayName": "World Table",
  "binaryFile": "Table_World_Data.rdf",
  "alignment": 4,
  "headerSize": 4,
  "fields": [
    {
      "name": "tblidx",
      "displayName": "ID",
      "type": "uint32",
      "key": true
    },
    {
      "name": "szName",
      "type": "string",
      "size": 33
    },
    {
      "name": "vStart",
      "type": "vector3"
    },
    {
      "name": "values",
      "type": "array",
      "elementType": "int32",
      "count": 5
    }
  ]
}
```

### Supported Field Types

| Type | Aliases | Description | Size |
|------|---------|-------------|------|
| `int8` | `char`, `byte` | Signed 8-bit integer | 1 |
| `uint8` | `uchar`, `ubyte`, `BYTE` | Unsigned 8-bit integer | 1 |
| `int16` | `short` | Signed 16-bit integer | 2 |
| `uint16` | `ushort`, `WORD` | Unsigned 16-bit integer | 2 |
| `int32` | `int`, `long` | Signed 32-bit integer | 4 |
| `uint32` | `uint`, `ulong`, `DWORD`, `TBLIDX` | Unsigned 32-bit integer | 4 |
| `int64` | `longlong` | Signed 64-bit integer | 8 |
| `uint64` | `ulonglong`, `QWORD` | Unsigned 64-bit integer | 8 |
| `float` | `single` | 32-bit floating point | 4 |
| `double` | - | 64-bit floating point | 8 |
| `bool` | `boolean` | Boolean value | 1 |
| `string` | `str`, `ansi` | ANSI string | Specify `size` |
| `wstring` | `wstr`, `unicode`, `WCHAR` | Unicode string | Specify `size` |
| `vector2` | `vec2`, `float2` | float[2] | 8 |
| `vector3` | `vec3`, `float3`, `CNtlVector` | float[3] | 12 |
| `vector4` | `vec4`, `float4` | float[4] | 16 |
| `bytes` | `binary`, `blob` | Raw bytes | Specify `size` |
| `array` | `array1d` | 1D array | Specify `elementType` + `count` |
| `array2d` | - | 2D array | Specify `elementType` + `count` + `count2` |

### Array Display Modes

Arrays support three display modes via `displayMode` property:

| Mode | Description | Example |
|------|-------------|---------|
| `expanded` | Show each element separately (default) | `test[0]: 1`, `test[1]: 2`, `test[2]: 3` |
| `compact` | Show as comma-separated string | `test[3]: "1,2,3"` |
| `rowExpanded` | 2D array row-by-row | `test[0][x]: "1,2"`, `test[1][x]: "3,4"` |

## API Usage

### C++ Usage

```cpp
#include "BinTable/Api.h"

// Create Engine
auto handle = BinTable_Create();
BinTable_Initialize(handle, "schemas", "data/rdf");

// Open Table
BinTable_OpenTable(handle, "WorldTable");

// Read Data
int count = BinTable_GetRecordCount(handle);
const char* json = BinTable_GetRecord(handle, 0);
// Use json...
BinTable_FreeString(json);

// Cleanup
BinTable_Destroy(handle);
```

### C# Usage

```csharp
using BinTable.UI.Services;

var service = new TableService();
service.Initialize("schemas", "data/rdf");

service.OpenTable("WorldTable");
var count = service.GetRecordCount();
var json = service.GetRecordJson(0);

service.Dispose();
```

## Data Flow

```
┌─────────────────┐     JSON      ┌─────────────────┐
│   Avalonia UI   │◄────────────►│  BinTable.Core  │
│   (C# MVVM)     │   P/Invoke   │  (C++ DLL)      │
└─────────────────┘               └─────────────────┘
                                          │
                              Schema ─────┼───── Binary
                              (.json)     │     (.rdf)
                                          ▼
                                  ┌───────────────┐
                                  │  File System  │
                                  └───────────────┘
```

## Roadmap

- [x] Core Architecture Setup
- [x] Schema Parsing
- [x] Binary Read/Write
- [x] C API Export
- [x] P/Invoke Encapsulation
- [x] Basic UI Framework
- [x] Field Editing
- [x] Multi-language Support (CN/EN)
- [x] Theme Switching (Light/Dark)
- [x] Version History & Backup Restore
- [x] Icon Display Support
- [x] Change Tracking & Diff View
- [x] Record Add/Delete/Duplicate
- [x] AOT Publishing Support
- [x] Array Type Support (1D/2D)
- [ ] Variable-length String Support
- [ ] Nested Struct Support
- [ ] 1D Array in Nested Structs
- [ ] Undo/Redo

---

## License

MIT License
