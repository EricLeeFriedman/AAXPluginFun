# HelloGain

A gain and delay plugin built with JUCE 9.0.7. On macOS it builds as AAX (Pro Tools), VST3 and a standalone app.

## Build

Install Xcode and CMake, then run this in the project folder. The first run downloads JUCE.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release -R AudioTests --output-on-failure
```

The app and plugins are then in `build/HelloGain_artefacts/Release`. Use `-DCMAKE_BUILD_TYPE=Debug` for a build you can step through.

## Try it

- **Without Pro Tools:** open `build/HelloGain_artefacts/Release/Standalone/HelloGain.app`. It mutes its input at first to prevent feedback, so use headphones before you unmute it.
- **In Pro Tools Developer:** copy `build/HelloGain_artefacts/Release/AAX/HelloGain.aaxplugin` to `/Library/Application Support/Avid/Audio/Plug-Ins`. Regular Pro Tools won't load it, because it is unsigned.

## Share it

Every push to `main` builds and tests the macOS version on GitHub. If it passes, it publishes a new release by itself, numbered `v0.1.1`, `v0.1.2` and so on. If it fails, nothing is published.

This link always gives the newest release:

- [Mac](../../releases/latest/download/HelloGain-macOS.zip)

Testers follow [INSTALL.md](INSTALL.md).

## Where things are

- `Source/PluginProcessor.cpp`: the audio code, Gain and Delay parameters
- `Source/PluginEditor.cpp`: the window and knobs
- `Tests/AudioTests.cpp`: the audio tests

## License

HelloGain is licensed under [AGPLv3](LICENSE), and uses JUCE under the same license. Distributing a closed-source version would need a JUCE commercial license.
