![banner](@ezanism.gif)

updated to 0.750 (version-70bb79661b974de9) (thanks to angek0870)

soon to add : luarmor support(experimental), luraph obfuscator support, etc

credit : https://github.com/nildadevalt/module

## Requirements

- **OS:** Windows 10 / 11 (x64)
- **IDE / Build Tools:** Visual Studio 2022 or 2026 (with **Desktop development with C++** workload)
- **Platform Toolset:** `v145` (default in `Orion.vcxproj`) or `v143` (VS 2022)
- **Windows SDK:** `10.0`
- **C++ Standard:** C++20 (`/std:c++20`)
- **Dependencies:** All third-party libraries (`cpr`, `curl`, `imgui`, `ixwebsocket`, `luau`, `mbedtls`, `nlohmann`, `psa`, `tovek`, `zstd`) are already vendored under `third_party/` — no separate `vcpkg` install needed.

## Build

### Visual Studio
1. Open `Orion.sln`.
2. Select configuration **`Release`** and platform **`x64`**.
3. Build the solution (`Ctrl+Shift+B`).

### MSBuild CLI (Developer PowerShell for VS)
```powershell
msbuild Orion.sln /p:Configuration=Release /p:Platform=x64 /m /v:minimal
```

If building with Visual Studio 2022 (`v143` toolset) or overriding the embedded version:
```powershell
msbuild Orion.sln /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143 /p:OrionVersion=1.0.4 /m /v:minimal
```

### Output
- `build/bin/x64/Release/Module.dll`
- `build/bin/x64/Release/decompiler.exe`
