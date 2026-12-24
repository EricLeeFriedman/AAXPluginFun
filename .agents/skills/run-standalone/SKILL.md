---
name: run-standalone
description: >-
  Build, test, ad-hoc code-sign, and launch a JUCE plugin from this repository as a
  local standalone app. Use whenever the user invokes /run-standalone or asks to run,
  build and run, launch, preview, or open a plugin (or a specific named plugin) as a
  standalone app.
---

# Run Plugin as Standalone App

Builds a JUCE plugin's `Standalone` target from this repository, verifies its audio
tests, ad-hoc code-signs the macOS `.app` bundle, and opens it locally. Supports
repositories with one or multiple JUCE plugins.

## Steps

### 1. Discover and Select the Plugin

Do not hardcode a plugin name. Inspect the repository's `CMakeLists.txt` files
(excluding `build/` and `_deps/`) for `juce_add_plugin(...)` declarations:

- Record each plugin's:
  - **CMake target name** (first argument to `juce_add_plugin`, e.g. `HelloGain`)
  - **`PRODUCT_NAME`** (falls back to the CMake target name if omitted)
  - **`FORMATS`** (confirm `Standalone` is enabled)
  - **CMake root directory** (the top-level directory containing the `project(...)`
    that includes this plugin) and corresponding build directory (usually `build`).
- Match the user's request (case-insensitive against target name, `PRODUCT_NAME`, or
  subdirectory name):
  - **Single plugin in repo** and none specified: select it automatically.
  - **Multiple plugins in repo** and none specified (or ambiguous match): list the
    discovered plugins and ask the user which one to run (use `ask_question` when
    there are 2+ choices).
  - **Plugin not found** or `Standalone` missing from `FORMATS`: report the
    available plugins/formats and stop.

### 2. Locate CMake and Configure (if needed)

- Default build configuration is `Release` (use `Debug` if the user asks for a debug
  build).
- On macOS, check `cmake` / `ctest` on `PATH` and fall back to
  `/Applications/CMake.app/Contents/bin/cmake` and
  `/Applications/CMake.app/Contents/bin/ctest`.
- If `<build_dir>/CMakeCache.txt` does not exist, or its `CMAKE_BUILD_TYPE:STRING=`
  does not match `<Config>`, configure first:
  ```bash
  cmake -S <cmake_root> -B <build_dir> -DCMAKE_BUILD_TYPE=<Config>
  ```
  *(First-time configuration fetches JUCE via `FetchContent` and requires network
  access; subsequent reconfigurations with `build/_deps/juce-src` present work
  offline.)*

### 3. Build Standalone Target and Run Tests

1. Build the selected plugin's standalone target (plus its test target if present in
   CMake — e.g. `<Target>Tests`, or check `ctest -N` / `add_executable` in
   `CMakeLists.txt` for matching test targets):
   ```bash
   cmake --build <build_dir> --config <Config> --target <Target>_Standalone <TestTargets> --parallel 8
   ```
2. Run CTest for the plugin's audio tests (filter with `-R` if multiple plugins have
   distinct test suites, or run the repo's audio tests when shared):
   ```bash
   ctest --test-dir <build_dir> -C <Config> --output-on-failure
   ```
3. **Stop if the build or tests fail** and report the failure instead of launching a
   stale or broken app.

### 4. Ad-Hoc Sign and Launch (macOS)

1. Locate the built app bundle under:
   `<build_dir>/**/<Target>_artefacts/<Config>/Standalone/<ProductName>.app`
2. Ad-hoc sign and verify the bundle (required on Apple Silicon after CMake/JUCE
   modifies bundle resources):
   ```bash
   codesign --force --deep --sign - "<AppPath>"
   codesign --verify --deep --strict "<AppPath>"
   ```
3. Close any already-running instance of `<ProductName>` so macOS launches the newly
   built binary instead of focusing an older window, then open the app:
   ```bash
   pkill -x "<ProductName>" 2>/dev/null || true
   open "<AppPath>"
   ```
   *(Try sandboxed first; `pkill` and `open` talk to host processes/LaunchServices
   and typically require running outside the sandbox if blocked.)*

### 5. Launch (Windows)

On Windows, locate `<build_dir>\...\<Target>_artefacts\<Config>\Standalone\<ProductName>.exe`,
stop any running `<ProductName>.exe`, and launch it.

## Verification

Confirm that:
- The standalone target compiled cleanly.
- Relevant `AudioTests` passed.
- `codesign --verify --deep --strict "<AppPath>"` succeeded (macOS).
- The app launched without error; report the plugin name, config, test status, and
  remind the user (if helpful) to use headphones before unmuting audio input in
  Settings.
