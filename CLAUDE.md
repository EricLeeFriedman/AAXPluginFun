# HelloGain

JUCE 9.0.7 gain and delay plugin (AAX, VST3, Standalone), built with CMake for macOS. The owner is learning plugin development, so explain audio and JUCE concepts briefly when you use them.

## Commands (macOS)

- Build and test on a Mac:
  - `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`
  - `cmake --build build --config Release --parallel 4`
  - `ctest --test-dir build -C Release -R AudioTests --output-on-failure`
- JUCE's source and docs, after the first build: `build/_deps/juce-src`. Read its `README.md` and `BREAKING_CHANGES.md` rather than relying on memory of older versions.

## Rules

- `processBlock` runs on the audio thread: no locks, memory allocation, file access or logging.
- Smooth every gain-like change, or it clicks.
- Never change existing parameter IDs (`gain`, `delayTime`, `delayFeedback`, `delayMix`) or the plugin codes in `CMakeLists.txt`: saved sessions depend on them.
- For any change to the audio code, add or update a check in `Tests/AudioTests.cpp` and run it. Compiling isn't proof that it sounds right.
- Don't edit anything in `build/`.
- Every push to `main` publishes a public release that testers download. Build and test before you push.
