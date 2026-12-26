# Ib.Cpp.Api.Client (rewrite)

This folder contains the start of the rewritten **Ib.Cpp.Api.Client** project (the folder name is `Library/` for now, but the project/CMake naming uses `Ib.Cpp.Api.Client`).

## What is here now
- `CMakeLists.txt`: generates C++ bindings from `../proto/*.proto` and builds them as a static library (`ibkr_proto`, alias `Ib.Cpp.Api.Client::proto`).
- `build.sh`: checks local build dependencies and builds the proto bindings.

## Build (proto bindings)
From this folder:

```bash
cd Library
./build.sh
```

This configures `Library/build/` by default and builds the `ibkr_proto` target.

Generated sources/headers are placed under:

- `Library/build/generated/ibkr/proto/`

Manual equivalent (from inside `Library/`):

```bash
cmake -S . -B build
cmake --build build --target ibkr_proto -j
```

## Notes
- The `.proto` schema source of truth is `../proto/`.
- The reference IBKR implementation is in `../IBKR/` (including pre-generated `protobufUnix/` sources for comparison).
- `Library/build/` is ignored by `Library/.gitignore`.
