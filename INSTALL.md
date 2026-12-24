# Install HelloGain

This is an unsigned test build. The plugin needs **Pro Tools Developer**, because regular Pro Tools won't load it. The app runs on its own, without Pro Tools.

## Download

Get the newest build for [Mac](../../releases/latest/download/HelloGain-macOS.zip) or [Windows](../../releases/latest/download/HelloGain-Windows.zip).

## Mac: Pro Tools plugin

1. Quit Pro Tools Developer and unzip `HelloGain-macOS.zip`.
2. In Finder, choose Go > Go to Folder and enter `/Library/Application Support/Avid/Audio/Plug-Ins`.
3. Drag `HelloGain.aaxplugin` into that folder and enter your Mac password if asked.
4. macOS blocks downloaded plugins that Apple hasn't checked. To allow this one, open Terminal and run:

   ```
   sudo xattr -dr com.apple.quarantine "/Library/Application Support/Avid/Audio/Plug-Ins/HelloGain.aaxplugin"
   ```

5. Open Pro Tools Developer and insert HelloGain on an audio track.

## Mac: standalone app

1. Unzip `HelloGain-macOS.zip` and drag `HelloGain.app` into Applications.
2. macOS blocks the app for the same reason as the plugin. Open Terminal and run:

   ```
   xattr -dr com.apple.quarantine /Applications/HelloGain.app
   ```

3. Open HelloGain and allow microphone access when asked.
4. Put headphones on. In the bar at the top, choose Settings, then untick "Mute audio input".

## Windows: Pro Tools plugin

1. Quit Pro Tools Developer and unzip `HelloGain-Windows.zip`.
2. Copy the `HelloGain.aaxplugin` folder to `C:\Program Files\Common Files\Avid\Audio\Plug-Ins`.
3. Open Pro Tools Developer and insert HelloGain on an audio track.

## Windows: standalone app

1. Open `HelloGain.exe`. Its window can take 5 to 10 seconds to appear.
2. Put headphones on. In the bar at the top, choose Settings, then untick "Mute audio input".

## What to check in Pro Tools

- At 0 dB Gain and 0% Delay Mix, the track sounds the same with the plugin bypassed or active.
- Turning the Gain or Delay Mix knobs during playback changes the sound smoothly, without clicks.
- Turning up Delay Mix adds echoes spaced by Time (ms) that repeat according to Feedback (%).
- At the bottom of the Gain knob (-60 dB), the track is silent (including any delay tail).
- After you save, close and reopen the session, all knobs are where you left them.
