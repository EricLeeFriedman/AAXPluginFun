# HelloGain

A volume knob plugin built with JUCE 9.0.7. On Windows it builds as AAX (Pro Tools), VST3 and a standalone app.

## Build

Run `build.cmd` in this folder. The first run downloads JUCE, so it takes longer. It uses Visual Studio's own CMake and finishes by running the audio test.

Use `build.cmd Debug` for a build you can step through.

## Try it

- **Without Pro Tools:** run `build\HelloGain_artefacts\Release\Standalone\HelloGain.exe`. It mutes its input at first to prevent feedback, so use headphones before you unmute it.
- **In Pro Tools Developer:** copy `build\HelloGain_artefacts\Release\AAX\HelloGain.aaxplugin` (a folder) to `C:\Program Files\Common Files\Avid\Audio\Plug-Ins`. Windows asks for administrator permission. Regular Pro Tools won't load it, because it is unsigned.

## Share it

GitHub builds and tests the Windows version on every push to `main`. To build both Mac and Windows and publish them on the Releases page, push a version tag, or create a release with a new `v` tag on that page:

```
git tag v0.1.0
git push origin v0.1.0
```

The repo is private, so invite each tester under Settings > Collaborators. They follow [INSTALL.md](INSTALL.md).

## Where things are

- `Source/PluginProcessor.cpp`: the audio code and the Gain parameter
- `Source/PluginEditor.cpp`: the window and knob
- `Tests/AudioTests.cpp`: the audio test

## License

HelloGain is licensed under [AGPLv3](LICENSE), and uses JUCE under the same license. Distributing a closed-source version would need a JUCE commercial license.
