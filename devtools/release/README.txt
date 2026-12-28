FALLOUT 4 RT FOR AMD CARDS  (test version)
Direct3D 12, ray tracing and AMD FSR upscaling for Fallout 4 1.10.163.

YOU NEED
- The GOG version of Fallout 4, version 1.10.163, with its original Fallout4.exe.
  Steam's version does not work, and neither do newer versions of the game.
- A graphics card with ray tracing. Tested on one card only: Radeon RX 7900 XTX.
- Linux with Proton (tested), or Windows 10/11 64-bit (NOT tested).

INSTALL ON WINDOWS
1. Unpack this whole zip anywhere.
2. Run Install.exe and check the game folder it shows.
   The program is not signed, so Windows may warn about it. Its source is in the project: devtools/release/install.cpp
3. Start the game as usual. If you never ran it before, open the game's launcher once and set your resolution and borderless.

INSTALL ON LINUX
1. Unpack this whole zip anywhere and open a terminal in it.
2. ./install.sh "/path/to/Fallout 4"
3. Start it with ./start-linux.sh "/path/to/Fallout 4"  (needs Steam with Proton Experimental installed),
   or from Heroic or Lutris with a recent Proton.
   The first start sets your screen's resolution (it prints which). For another one, on the first start: RES=2560x1440 ./start-linux.sh "/path/to/Fallout 4"
   start-linux.sh keeps its own saves folder in ~/.local/share/fallout4-rt. To use the saves you already have, start the game
   from the launcher you used before.

The installer keeps your original exe as Fallout4_original.exe and changes nothing if your exe is not the right one.
Try it with a backup of your saves. No mods have been tested. Ordinary ones should work; F4SE and mods that need it may not.

SETTINGS
In the game: Settings > Display. Rows marked "(restart)" need a restart.
The game's own detail presets (Low to Ultra) are in its launcher; without one it runs close to Medium.
"Monitor" picks the screen to play on, at once. In borderless the game fills that screen and keeps its resolution.
The row is only there with two or more screens.
For more fps, set Upscaling to Balanced or Performance. Set the game to borderless at your screen's resolution.
The first minutes stutter while shaders are prepared; that goes away.

RADEON RX 9000: AMD's Ray Regeneration is included but has NEVER BEEN RUN. To try it, set the environment variable
F4RHI_RTDENOISE=fsr before starting the game.

UNINSTALL
Windows: run Uninstall.bat.   Linux: ./install.sh --uninstall "/path/to/Fallout 4"
f4rhi.log, f4rhi.ini and f4rhi_pipelines.bin in the game folder can then be deleted.

PROBLEMS
f4rhi.log in the game folder says what went wrong. Project page: https://github.com/local-ai-demon/Fallout4-RT-AMD

CREDITS
Based on Fallout4-RT by theSchizz92 and the f4rhi contributors: https://github.com/theSchizz92/Fallout4-RT
Built on f4_decomp by momusdigital and contributors: https://github.com/momusdigital/f4_decomp
FSR by AMD. Licences are in the "licences" folder.
This package has no game files in it; you need your own copy of the game. Not affiliated with or endorsed by Bethesda, ZeniMax or AMD.
