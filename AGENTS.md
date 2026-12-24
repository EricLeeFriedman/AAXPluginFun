---
description: Workspace rules and development guidelines for the AAXPluginFun multi-plugin JUCE repository.
---

# AAXPluginFun

Multi-plugin JUCE 9.0.7 repository (AAX, VST3, Standalone) built with CMake. Each plugin lives in its own top-level folder (starting with `HelloGain/`) and shares the single JUCE 9.0.7 checkout fetched by the root `CMakeLists.txt`.

The owner is learning plugin development, so explain audio and JUCE concepts briefly when you use them.

## Repository Layout

- `CMakeLists.txt`: Root build configuration — fetches JUCE 9.0.7 once, defines shared `AAXPLUGINFUN_FORMATS`, enables CTest, and includes each plugin via `add_subdirectory(...)`.
- `<PluginName>/`: Self-contained plugin directory with its own `CMakeLists.txt`, `Source/`, and `Tests/`.
  - `HelloGain/`: The volume knob plugin (`HelloGain/Source/`, `HelloGain/Tests/`, `HelloGain/CMakeLists.txt`).
- `.agents/skills/run-standalone/`: Antigravity skill (`/run-standalone`) for building, testing, ad-hoc signing, and launching any plugin's standalone app locally.

### Adding a New Plugin

1. Create `<NewPlugin>/` with `CMakeLists.txt`, `Source/`, and `Tests/AudioTests.cpp`.
2. In `<NewPlugin>/CMakeLists.txt`, call `juce_add_plugin(<NewPlugin> ...)` with a unique `BUNDLE_ID`, unique 4-character `PLUGIN_CODE`, and `FORMATS ${AAXPLUGINFUN_FORMATS}`.
3. Register its audio test with `add_test(NAME <NewPlugin>_AudioTests COMMAND <NewPlugin>Tests)` so `ctest -R AudioTests` covers all plugins.
4. Add `add_subdirectory(<NewPlugin>)` to the root `CMakeLists.txt`.

## Commands & Skills

- **Quick local preview (macOS):** Use `/run-standalone` (`.agents/skills/run-standalone/SKILL.md`) to build, test, ad-hoc sign, and open a plugin's standalone app.
- **Full Mac build & test:** See "Build on a Mac" in `README.md`. On Apple Silicon, ad-hoc sign `.app`, `.aaxplugin`, and `.vst3` bundles (`codesign --force --deep --sign - <bundle>`) after building before running or copying into `/Library/Application Support/Avid/Audio/Plug-Ins/`.
- **Windows build & test:** `build.cmd` (or `build.cmd Debug`). Set `NOPAUSE=1` first so it doesn't wait for a keypress at the end.
- **JUCE source & docs:** Located in `build/_deps/juce-src` after the first configure. Read its `README.md` and `BREAKING_CHANGES.md` rather than relying on memory of older JUCE versions.

## Audio & JUCE Rules

- `processBlock` runs on the real-time audio thread: no locks, memory allocation, file access, or logging.
- Smooth every gain-like (or continuous amplitude/mix) change, or it clicks.
- Never change existing parameter IDs (e.g. `gain` in `HelloGain`) or a released plugin's `PLUGIN_MANUFACTURER_CODE`, `PLUGIN_CODE`, or `BUNDLE_ID` in `CMakeLists.txt`: saved DAW sessions depend on them.
- For any change to audio code, add or update a check in that plugin's `Tests/AudioTests.cpp` and run `ctest` to verify it. Compiling isn't proof that it sounds right.
- Never edit anything inside `build/`.

## Git Workflow Rules

- Do all commits and pushes directly on the `main` branch — do not create feature branches unless explicitly requested.
- Every push to `main` triggers GitHub Actions to build Mac and Windows and publish a public release that testers download. Always build and pass tests locally before pushing.
