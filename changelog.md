### v1.7.7
- Fixed a crash
- Adjusted the design of popups with choices but no text (thanks abb2k!)
- Added a setting to disable the popups so they are only used optionally by other mods

### v1.7.6
- Fixed broken tags in about.md
- Fixed weird text and heart positions

### v1.7.5
- Update to 2.2091

### v1.7.4
- Another crashfix (seriously, please send me your crashlogs if my mods are to blame)

### v1.7.3
- Added an API function that I need for a future mod
- Fixed a possible crash

### v1.7.2
- Added a "Voiceclips" option of one of the text sounds
- Added a lot of API stuff that noone will use

### v1.7.1
- The new voice blips have been added and some of the old ones were missing pitch variation
- Added more events for mod developers that probably will never be used... oh well.

### v1.7.0
- Added an event for other mods to be able to add any node where a character portrait would be.

### v1.6.0
- Updated to Geode v5.7.1
- Added custom keybinds using the new Keybinds system in Geode
- Reworked the way text gets rendered. (Sorry to all the QiblaFinder fans, your game will crash until ery gets his GitHub account back)

### v1.5.4
- Fixed a touch prio bug

### v1.5.3
- Updated to GD 2.2081 and Geode v5.0.0
- Disabled Custom Keybinds (dw, it will come back)

### v1.5.2
- Tweaked the rate of the text sounds for some characters
- Changed how the background animation changes frames
- Fixed Jackenstein's voice having a weird popping sound

### v1.5.1
- Updated to newer Geode version so that iOS 26 works that came out right after I submitted v1.5.0, just my luck!

### v1.5.0
- Added the new chapter 3 & 4 voices!
- Changed the voice of the shopkeeper and the diamond shopkeeper to more fitting ones

### v1.4.5
- Fixed a bug where buttons can't be pressed after handleTouchPrio

### v1.4.4
- Bumped to Geode 4.4.0
- Removed controller glyphs

### v1.4.3
- Fixed a crash that happened when using the mod comments mod for the first time. (I don't know, maybe this will help other mods as well)

### v1.4.2
- iOS support!

### v1.4.1
- Added a really cool guy (He's off-screen you can't see him)

### v1.4.0
- Made purchase popups look Deltarune as well!
- Made the character image spot able to hold multiple nodes inside
- Update to Geode 4.3.1

### v1.3.0
- Added Custom Keybinds support to MacOS!

### v1.2.9
- Fixed the crash that was born due to the fix

### v1.2.8
- Fixed a bug where the first dialog doesn't appear

### v1.2.7
- Fixed a crash that sometimes happened when speaking to the shopkeeper (and maybe other characters)

### v1.2.6 (never released)
- Reenabled grayscale dialog portraits on mac
- Added the option to switch between grayscale and colored dialog portraits

### v1.2.5
- Update to Geode 4.0.0-beta.1

### v1.2.4
- Port to 2.2074 and Geode 4.0.0
- Mac is back to colored dialog portraits until the bindings are found again

### v1.2.3
- Switch from getChildOfType to getChildByType because of it getting deprecated
- Fixed popups from user95401 mods creating weird Deltarune-GD crossbreeds

### v1.2.2
- Changed the github repo link because I finally changed my username

### v1.2.1
- Fixed a crash that sometimes happened when the top line of the textbox didn't exist
- Made it impossible for the textbox to end with an empty box

### v1.2.0
- Fixed a crash that happens if a DialogLayer scrolled without finishing the dialog first

### v1.1.9 (never released)
- Fixed a crash when not having shadows on (or Sans or Papyrus font)
- Fixed some text tags showing with Papyrus font

### v1.1.8
- Text rolling pause is no longer limited to frame rate!
- Fixed title positioning for titles that are multiple lines long
- Fixed a crash for special type of DialogLayer that I thought I have already fixed
- Now removing empty lines that are on the top of the textbox when opened

### v1.1.7
- Removed custom keybinds support for Android 32bit since it crashes the game

### v1.1.6
- Very quick crashfix

### v1.1.5 (never released)
- Custom Keybinds support for Windows and Android (mac doesn't have it)
- Animated Background toggler added!
- Setting to change to Undertale background added!
- Fixed crash for the type of dialog box that has multiple parts to it without exiting
- Reworked how DialogLayers get changed into FLAlertLayers

### v1.1.4
- A little bit of cleanup
- Crashfix
- Choices now show two lines of previous text instead of just one

### v1.1.3 (never released)
- Finally fixed choices not showing up (thanks prevter for having this bug and helping me fix it)
- Mod comments supported (kinda)

### v1.1.2
- Fixed star not fully disappearing
- Prevented the first line from being empty
- Animated corner pixels :D

### v1.1.1 (never released)
- Crashfix

### v1.1.0 (never released)
- Fixed text being cut off on wider screens while having restrict width on
- Fixed weirdness with Prism Menu
- Fixed weirdness with Death Tracker
- Fixed buttons not showing up (maybe?)
- Added drop shadow to text
- Added star to non dialog as well

### v1.0.0
- Different character text sounds and fonts
- Support for DialogLayer
- Reworked scrolling to be much simpler to work with
- Gave colored text a gradient almost like in the original game
- Made the text roll out like in the original game (including the sound)
- Added a mod icon!
- Licensed under GLGPLv2.1 license
- Choices.
- Created the Text box and got scrolling to work