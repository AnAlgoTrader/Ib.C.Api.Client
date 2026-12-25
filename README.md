# Ib.C.Api.Client

C++23 rewrite workspace for the IBKR API.

## Layout

- `library/` - `Ib.C.Api.Client` static library (proto + C++ API)
- `examples/` - standalone executable(s) that consume the library

## Build

Windows (PowerShell), from the repo root:

```powershell
.\build-windows.ps1
```

Linux (bash), from the repo root:

```bash
./build-linux.sh
```

Both scripts accept an optional configuration (default `Debug`) and build directory (default `build`):

```powershell
.\build-windows.ps1 -Configuration Release -BuildDir build-release
```

```bash
./build-linux.sh Release build-release
```

This builds the `Ib.C.Api.Client` library and the `ibkr_examples` executable (when `IBKR_BUILD_EXAMPLES=ON`, default).
