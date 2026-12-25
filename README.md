# Ib.C.Api.Client

A C++ static library (C++23).

## Build

Windows (PowerShell):

```powershell
.\scripts\build-windows.ps1
```

Linux (bash):

```bash
./scripts/build-linux.sh
```

Both scripts accept an optional configuration (default `Debug`) and build directory (default `build`):

```powershell
.\scripts\build-windows.ps1 -Configuration Release -BuildDir build-release
```

```bash
./scripts/build-linux.sh Release build-release
```

This produces the `Ib.C.Api.Client` static library target.
