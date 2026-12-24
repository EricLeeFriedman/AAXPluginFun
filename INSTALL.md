# Install HelloGain

This is an unsigned test build. It needs **Pro Tools Developer**, because regular Pro Tools won't load it.

## Download

The repo is private. Accept the GitHub invitation and sign in to GitHub first, or the page shows a 404 error. Then download the zip for your computer from the [Releases page](https://github.com/EricLeeFriedman/AAXPluginFun/releases).

## Mac

1. Quit Pro Tools Developer and unzip `HelloGain-macOS.zip`.
2. In Finder, choose Go > Go to Folder and enter `/Library/Application Support/Avid/Audio/Plug-Ins`.
3. Drag `HelloGain.aaxplugin` into that folder and enter your Mac password if asked.
4. macOS blocks downloaded plugins that Apple hasn't checked. To allow this one, open Terminal and run:

   ```
   sudo xattr -dr com.apple.quarantine "/Library/Application Support/Avid/Audio/Plug-Ins/HelloGain.aaxplugin"
   ```

5. Open Pro Tools Developer and insert HelloGain on an audio track.

## Windows

1. Quit Pro Tools Developer and unzip `HelloGain-Windows.zip`.
2. Copy the `HelloGain.aaxplugin` folder to `C:\Program Files\Common Files\Avid\Audio\Plug-Ins`.
3. Open Pro Tools Developer and insert HelloGain on an audio track.

## What to check

- At 0 dB, the track sounds the same with the plugin bypassed or active.
- Turning the knob during playback changes the volume smoothly, without clicks.
- At the bottom of the knob, the track is silent.
- After you save, close and reopen the session, the knob is where you left it.
