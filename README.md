# GP System

This project is a **general, modular genetic programming (GP) system** capable of solving a variety of problems. It is designed to be **efficient**, **flexible**, and **accessible**, with support for **native** builds as well as **WebAssembly (WASM)** builds for browser execution.  

The system uses **modern C++20 features**, including concepts for compile-time polymorphism, and supports multi-objective evolution experiments.

---

## Prerequisites

Before building, make sure the following tools are installed:

- **CMake >= 3.20**  
- **G++ / GCC / Clang** (C++23 support)
- **Ninja** 
- **Git**  
- **Python3**

## Setup Instructions

### 1. Clone the repository (with submodules)

```
git clone --recursive <repo-url> System
cd System
```

If you forgot ```-recursive``` or need to update submodules:

```
git submodule update --init --recursive
```

### 2. Setup Emscripten (for WebAssembly)

```
cd third-party/emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
cd ../../..
```

Optional: add the source command to your shell config (~/.bashrc) for persistent environment variables:

## Building

### 1. Native Build (terminal)

```
cmake --preset=native
cmake --build build/native
```

### 2. WebAssembly Build

```
cmake --preset=wasm
cmake --build build/wasm
```

## Running Tests

Run the ctest option:

```
cd build/native
ctest
```

Or run the executable directly:

```
./tests/run_tests
```

## Submodules

### Empirical

< ADD DESCRIPTION HERE >

### Emscripten

< ADD DESCRIPTION HERE >

## Scripts

< ADD DESCRIPTION HERE >

## Notes

< ADD DESCRIPTION HERE >

## License

< ADD DESCRIPTION HERE >