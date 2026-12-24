# HelloGain

A volume knob plugin built with JUCE 9.0.7. On Windows it builds as AAX (Pro Tools), VST3 and a standalone app.

## Build on a Mac

Install Xcode and CMake, then run this in the project folder. The first run downloads JUCE.

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release -R AudioTests --output-on-failure
```

The app and plugins are then in `build/HelloGain/HelloGain_artefacts/Release`.

## Build on Windows

Run `build.cmd` in this folder. The first run downloads JUCE, so it takes longer. It uses Visual Studio's own CMake and finishes by running the audio test.

Use `build.cmd Debug` for a build you can step through.

## Try it

- **Without Pro Tools:** run `build\HelloGain\HelloGain_artefacts\Release\Standalone\HelloGain.exe`. It mutes its input at first to prevent feedback, so use headphones before you unmute it.
- **In Pro Tools Developer:** copy `build\HelloGain\HelloGain_artefacts\Release\AAX\HelloGain.aaxplugin` (a folder) to `C:\Program Files\Common Files\Avid\Audio\Plug-Ins`. Windows asks for administrator permission. Regular Pro Tools won't load it, because it is unsigned.

## Share it

Every push to `main` builds and tests the Mac and Windows versions on GitHub. If both pass, it publishes a new release by itself, numbered `v0.1.1`, `v0.1.2` and so on. If either fails, nothing is published.

These links always give the newest release:

- [Mac](../../releases/latest/download/HelloGain-macOS.zip)
- [Windows](../../releases/latest/download/HelloGain-Windows.zip)

Testers follow [INSTALL.md](INSTALL.md).

## Where things are

Each plugin lives in its own folder and shares the JUCE 9.0.7 setup from the root `CMakeLists.txt`:

- `CMakeLists.txt`: shared JUCE 9.0.7 setup and list of plugin folders
- `HelloGain/CMakeLists.txt`: HelloGain plugin definition and test target
- `HelloGain/Source/PluginProcessor.cpp`: the audio code and the Gain parameter
- `HelloGain/Source/PluginEditor.cpp`: the window and knob
- `HelloGain/Tests/AudioTests.cpp`: the audio test

## License

HelloGain is licensed under [AGPLv3](LICENSE), and uses JUCE under the same license. Distributing a closed-source version would need a JUCE commercial license.
