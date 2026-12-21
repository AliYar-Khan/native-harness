# Development guide

## Toolchain

Use a C++20-capable GCC or Clang compiler, CMake 3.25+, Ninja, and Git.
On Fedora, the core tools can be installed with:

```bash
sudo dnf install gcc-c++ cmake ninja-build git
```

## Standard workflow

```bash
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

After changing CMake configuration, rerun the configure preset. CMake
will also reconfigure automatically when it detects relevant changes.

## Build directories

Presets create isolated build trees:

- `build/debug`
- `build/release`

Do not commit build output. It is excluded by `.gitignore`.

## Dependencies

Third-party dependencies are declared centrally in
`cmake/Dependencies.cmake`. Pin dependencies to explicit versions or
release tags. Avoid adding a dependency for functionality that can be
implemented cleanly with the standard library.

## Compiler warnings

Project targets use the warning policy in
`cmake/CompilerWarnings.cmake`. Warnings-as-errors is opt-in:

```bash
cmake --preset debug -DNATIVE_HARNESS_WARNINGS_AS_ERRORS=ON
```

Fix warnings in project code rather than suppressing them globally.
Third-party dependencies are not given the project's warning flags.

## Tests

Add test cases under `tests/`. Catch2 test discovery registers them with
CTest, so use:

```bash
ctest --preset debug
```

For more detail:

```bash
ctest --test-dir build/debug --output-on-failure
```

## Coding conventions

- Target C++20; do not enable compiler-specific language extensions.
- Prefer standard-library facilities before adding dependencies.
- Keep headers self-contained and avoid unnecessary global state.
- Keep platform-specific code behind clear interfaces.
- Treat compiler warnings as defects to investigate.