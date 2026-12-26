# Library (rewrite)

This folder is the start of a rewritten IBKR C++ API client.

## What is here now
- `CMakeLists.txt`: builds the IBKR protobuf definitions from `../proto` into a static library target named `ibkr_proto` (alias `ibkr::proto`).

## Build (proto bindings)
From the repo root:

```bash
cmake -S . -B build
cmake --build build --target ibkr_proto -j
```

Generated sources/headers are placed under:

- `build/Library/generated/ibkr/proto/`

## Notes
- The `.proto` schema source of truth is `../proto/`.
- The reference IBKR implementation is in `../IBKR/` (including pre-generated `protobufUnix/` sources for comparison).
