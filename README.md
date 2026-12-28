# WardenSTL - Simple header-only C++ Standard Template Library

WardenSTL is a lightweight, header-only implementation of the C++ Standard Template Library (STL), designed for freestanding environments and resource-constrained systems where the standard library may be unavailable or unsuitable.

It provides fundamental utilities and functionality inspired by the C++ standard library, along with additional components useful in low-level software development.

The project aims to maintain compatibility with C++98/03 while backporting functionality from newer C++ standards and providing modern C++ features wherever possible.

## Main Features

- No dynamic memory allocation required by default
- No dependency on RTTI
- Fixed size containers (in progress)
- CRC calculations (planned)
- Checksum and hash functions
- Error handling
- Independent of the hosted C++ standard library
- Low-level allocator support (`Allocator` interface, `BumpAllocator`)
- Flexible container architecture separating storage from container logic
- Compile-time features:
  - Rich type traits and meta-programming infrastructure
  - Strong constexpr support
- Templates for buffers, streams (will be added soon)
- Minimal usage of virtual functions. They are used only if they are really needed
- Doxygen generated documentation
- Header-only implementation
- Thorough testing:
  - Tested with popular [Apple Clang](https://opensource.apple.com/projects/llvm-clang/), [Clang](https://clang.llvm.org), [Intel oneAPI DPC++/C++ Compiler](https://www.intel.com/content/www/us/en/developer/tools/oneapi/dpc-compiler.html), [GCC](https://gcc.gnu.org), and [MSVC](https://visualstudio.microsoft.com/vs/features/cplusplus/) compilers
  - Different architectures: x86 (`amd64`, `i386`), ARM (`armhf`, `arm64` — native testing on `macos-latest` for `arm64`), PowerPC (`ppc64le`), z/Architecture (`s390x`), RISC-V (`riscv64`)
  - Continuous integration and automated testing via GitHub Actions

## Installation

WardenSTL is a header-only library and requires no separate
installation or build step.

Simply clone the repository or copy it into your project.
All public headers are located in the `include` directory.

Add this directory to your compiler's include paths to
start using the library.

## Development Setup

Run the setup script located at the `scripts` folder to set up a Python virtual environment (needed for `SCons`).

For Linux/MacOS:

```sh
./scripts/setup.sh
```

For Windows:

```powershell
./scripts/setup.ps1
```

If you're using VS Code, select `.venv` as the Python interpreter. New integrated terminals will automatically activate the environment. Or you can run the `Setup Development Environment` task instead.

> [!NOTE]
> Setting up the development environment on your local machine
> is recommended for additional testing scenarios. A
> preconfigured development container is also available
> as an alternative.

## Developing

Everything is done using `SCons` build system. Helpful information about options can be revealed by `scons --help`.

If you're using VS Code, preconfigured tasks are available for use.

### Syntax checks, unit tests & sanitizers

Syntax checks, unit tests, and sanitizers can be run with different compilers and target architectures using the following options:

- `--compiler` — supports `g++`, `clang++`, `cl`, `icpx`. If not specified, what SCons determines will be used.
- `--cppstd` — C++ version, `98`, `11` (default), `14`, `17`, `20`, `23`
- `--architecture` — available architectures are `native` (default), `amd64`, `i386`, `armhf`, `ppc64le`, `s390x`, `riscv64`
- `--sanitizer-type` — enables the sanitizers, `address` (ASan) or `thread` (TSan) paired with UBSan

> [!WARNING]
> Sanitizer availability depends on the compiler and target
> architecture. ASan is supported by GCC, Clang, and MSVC,
> while TSan is supported by GCC and Clang.
>
> MSVC does not support combining ASan with UBSan through
> this configuration.

To run syntax checks, execute:

```sh
scons syntax_check
```

To build and run unit tests, execute:

```sh
scons run_test
```

### Generating documentation

Doxygen documentation is present in code and can be generated and viewed.

> [!IMPORTANT]
> Make sure `doxygen` is installed to proceed

To generate documentation, execute:

```sh
scons docs
```

### Linting

> [!IMPORTANT]
> Make sure `clang-tidy` is installed to proceed

Supported options:

- `--cppstd` — C++ version, `98`, `11` (default), `14`, `17`, `20`, `23`
- `--linter-autofix` — by default linter shows only warnings, to apply fixes automatically use this option

To run the linter, execute:

```sh
scons linter
```

### Cleaning up

Simply run `scons -c` to remove build files.

## Acknowledgments

This library was inspired by the [Embedded Template Library (ETL)](https://github.com/ETLCPP/etl), and some parts of the code were adapted from it.
