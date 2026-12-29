> [!IMPORTANT]
> ## This project has moved to [Afterglow](https://github.com/local-ai-demon/afterglow)
> All new work happens there: ray-traced lighting, frame generation, low latency, volumetric smoke and more.
> Afterglow is a plugin for the Fallout 4 Script Extender (F4SE), so it no longer changes `Fallout4.exe`.
>
> **Afterglow has no ready-made download yet**, only source code. The [last releases of this version](https://github.com/local-ai-demon/Fallout4-RT-AMD/releases)
> stay up, but will not get updates. Before you switch, uninstall this version to get your original `Fallout4.exe` back.
>
> Questions and problems: please use [Afterglow's Issues page](https://github.com/local-ai-demon/afterglow/issues).

<div align="center">

# Fallout 4 RT for AMD

**Real ray tracing and AMD FSR for Fallout 4, made to run on Radeon cards.**

Lamps that cast shadows. Alleys that are actually dark. Firelight that glows on brick.<br>
The same Commonwealth you know, lit the way it should have been.

[![Release](https://img.shields.io/github/v/release/local-ai-demon/Fallout4-RT-AMD?include_prereleases&label=download&color=red)](https://github.com/local-ai-demon/Fallout4-RT-AMD/releases)
[![Issues](https://img.shields.io/github/issues/local-ai-demon/afterglow)](https://github.com/local-ai-demon/afterglow/issues)

### [Download](https://github.com/local-ai-demon/Fallout4-RT-AMD/releases) &nbsp;|&nbsp; [Install](#install) &nbsp;|&nbsp; [Pictures](#see-the-difference) &nbsp;|&nbsp; [FPS](#how-fast-is-it) &nbsp;|&nbsp; [Help](#something-wrong)

![Diamond City market, night: ray tracing off (left) and on (right)](docs/images/rt_market.jpg)

*Diamond City at night. Left: ray tracing off. Right: ray tracing on.*

</div>

> [!NOTE]
> **This is a beta, tested on one PC:** a Radeon RX 7900 XTX on Linux with Proton. It has not been tried on Windows, on RX 9000 (RDNA 4),
> NVIDIA or Intel cards, or with HDR output.

## What you get

| | |
|---|---|
| **Ray-traced sunlight** | Soft sun shadows that reach the whole street, and sun shafts traced through the scene |
| **Ray-traced lamps** | Lamps, bulbs and fires cast real shadows from people, pipes and furniture |
| **Bounced light** | Light bounces once off walls and floors, so shade looks like shade instead of a flat grey |
| **AMD FSR upscaling** | Gets back much of the fps that ray tracing costs. The menu has Auto, DLSS and FSR |
| **Smoother play** | Work against stutter, shorter loads, and fixes for playing above 60 fps |
| **Pick your monitor** | Choose which screen to play on, right in the menu. The game moves there at once and fills it (new in v1.1 alpha 1) |
| **Settings in the game** | Everything is in the normal Settings > Display menu |

Ray-traced metal reflections are there too, off by default. Turn on "Reflections" in the Display menu to try them.

## Will it run on my PC?

| You have | Does it work? |
|---|---|
| **GOG Fallout 4, version 1.10.163**, with its original exe | **Yes, this is the one you need** |
| Steam's Fallout 4, or a newer version of the game | No. The installer stops and changes nothing |
| Radeon RX 7000 (RDNA 3) | Yes. Tested on an RX 7900 XTX |
| Radeon RX 9000 (RDNA 4) | Should work, not tested. [What to expect](#got-an-rx-9000-card) |
| NVIDIA or Intel card with ray tracing | Not tested. The download has no DLSS files |
| Linux with Proton | Yes, tested |
| Windows 10 or 11, 64-bit | Should work, not tested on a real Windows PC yet |
| Ordinary mods (`.esp`, `.esm`, `.ba2`, textures) | Should work, not tested |
| F4SE and mods that need it | Not tested, may not work |

## Install

**Back up your saves first.** Then [download the latest release](https://github.com/local-ai-demon/Fallout4-RT-AMD/releases) and unpack the whole zip.
**v1.1 alpha 1** has the newest features and the least testing; **v1.0 beta 1** is the steadier choice.

**Linux** (needs Steam with Proton Experimental installed)

```bash
./install.sh "/path/to/Fallout 4"
./start-linux.sh "/path/to/Fallout 4"
```

**Windows**

1. Run `Install.exe` and check the game folder it shows.
2. Start the game as usual.

**Is it safe for my game?** The installer patches your own `Fallout4.exe`, keeps the original as `Fallout4_original.exe`, and can undo everything:
`Uninstall.bat` on Windows, `./install.sh --uninstall` on Linux. If your exe is not the right one, it changes nothing. There is no game file in the
download, and the installers' source is in `devtools/release`.

The first minutes stutter while the game prepares its shaders. That goes away and is remembered for next time.

## See the difference

Left: ray tracing off. Right: on, at the default settings. Both use FSR Quality.

**The Prydwen.** The crew, the power armour and the pipes finally cast shadows.

![The Prydwen, main deck: ray tracing off (left) and on (right)](docs/images/rt_prydwen.jpg)

**Faneuil Hall street, by day.** Tall buildings shade the street, and the buildings behind it.

![Faneuil Hall street, day: ray tracing off (left) and on (right)](docs/images/rt_street.jpg)

**Faneuil Hall courtyard, by day.** The shaded side goes dark, and the fire stands out.

![Faneuil Hall courtyard, day: ray tracing off (left) and on (right)](docs/images/rt_square.jpg)

**The Third Rail entrance, Goodneighbor.** One lamp, and everything around it throws a shadow.

![The Third Rail entrance, Goodneighbor: ray tracing off (left) and on (right)](docs/images/rt_rail.jpg)

**Want to see it move?** This video from the original project shows the original game (left) and ray tracing with DLSS Quality (right), same walk, in 4K:

[![Fallout 4: original vs ray traced, side by side](https://img.youtube.com/vi/HeRGV1puz4U/maxresdefault.jpg)](https://youtu.be/HeRGV1puz4U)

## How fast is it?

Average fps on a **Radeon RX 7900 XTX** at 2560 x 1440 (Core i9-13900KF, Linux with Proton):

| Place | RT off | RT off + FSR | RT on | **RT on + FSR** |
|---|:---:|:---:|:---:|:---:|
| Diamond City market, night | 137 | 133 | 49 | **84** |
| The Prydwen, main deck | 242 | 237 | 116 | **150** |
| Faneuil Hall street, day | 108 | 104 | 103 | **124** |
| Faneuil Hall courtyard, day | 127 | 131 | 95 | **145** |
| The Third Rail entrance, Goodneighbor | 573 | 545 | 152 | **227** |

**In short: with ray tracing on, FSR gives you 20% to 71% more fps.** Expect less than these numbers while moving and in fights.

> [!TIP]
> **Need more fps?** Set **Upscaling** to **Balanced** or **Performance** in Settings > Display. They draw about 22% and 44% fewer pixels than Quality, so
> they will likely be faster with ray tracing on, for a softer picture. The gain has not been measured in these places.

<details>
<summary><b>How these numbers were measured</b></summary>

- FSR is the Quality mode, drawn at 1707 x 960. Without FSR the game is drawn at full size. Balanced draws at 1507 x 847 and Performance at 1280 x 720.
- Each number is the average of two runs of 8 seconds with a still camera and no frame cap. The two runs differed by 10% at most.
- The game's own detail settings were its built-in defaults, close to the Medium preset. High and Ultra will be slower.
- With ray tracing off, the graphics card is not the limit in these places, so FSR gains little or nothing. A lower FSR mode also gains less wherever the processor is the limit.
- "RT off" is this renderer with its ray tracing switched off, not the original game.
- FSR Ray Regeneration is not shown: it needs an RDNA 4 card and has never been run.

</details>

## Got an RX 9000 card?

RX 9000 (RDNA 4) cards have faster ray tracing hardware, and only they can use AMD's **FSR Ray Regeneration**, which cleans up ray-traced light. **We have
not run this project on one**, so these RX 9070 XT numbers are an **estimate, not a measurement** (same settings, RT on + FSR):

| View | RX 7900 XTX, measured | RX 9070 XT, estimated |
|---|---|---|
| Diamond City market, night | 84 | 85 to 105 |
| The Prydwen, main deck | 150 | 150 to 170 |
| Faneuil Hall street, day | 124 | 125 to 140 |
| Faneuil Hall courtyard, day | 145 | 145 to 175 |
| The Third Rail entrance, Goodneighbor | 227 | 225 to 265 |

In short: about the same speed as an RX 7900 XTX, up to about 25% faster.

**You can help.** Ray Regeneration is included but off by default, and has never been run. To try it, set the environment variable `F4RHI_RTDENOISE=fsr` before
starting the game, and [tell us what you see](https://github.com/local-ai-demon/afterglow/issues).

<details>
<summary><b>How the estimate was made</b></summary>

The gain is largest where ray tracing takes most of the frame. The estimate is
worked out from the time the RX 7900 XTX spent on ray tracing in each view, taking the RX 9070 XT as 5% to 35% faster in that part and 0% to 7%
slower in the rest, the range of [TechSpot's comparison of the two cards](https://www.techspot.com/review/3191-radeon-9070-xt-vs-radeon-7900-xtx/)
in other games. Drivers, the processor and the scene can move it outside this range.

Ray Regeneration support is in the code as an option, off by default (`F4RHI_RTDENOISE=fsr`), and covers the indirect light only. Its inputs pass
their offline tests, but it has never been run, so its picture and its cost are unknown and not part of the estimate.

</details>

## Something wrong?

Look at `f4rhi.log` in your game folder. It says in plain sentences what was switched on and why anything was not. Then
[open an issue](https://github.com/local-ai-demon/afterglow/issues) with your graphics card, your system and that log. The log can show folder names from your PC, so look through it first.

**Known problem:** hard black patches on the entrance steps of the Concord museum with ray tracing on.

<details>
<summary><b>What happens on different machines, and what the log says</b></summary>

`f4rhi.log` beside `f4rhi.dll` is written anew at every start. Its first lines say which mode, adapter and options
are in effect, and every fallback says why in a sentence:

| Machine | What happens |
|---|---|
| No Direct3D 12 | one message box (shown once), then the original Direct3D 11 renderer; `native mode failed` in the log |
| Direct3D 12 without DXR 1.1 | the game's own shadows and lights; the log says the ray view could not be made |
| No DLSS (not an NVIDIA card, or the DLL missing) | FSR upscaling, `FSR ...` |
| Neither DLSS nor FSR | full resolution with the game's own anti-aliasing; `DLSS: ...` |
| No Ray Reconstruction DLL | DLSS Super Resolution with our own denoisers |
| Display without HDR, or HDR off in Windows | SDR; `HDR output: off: ...` |

Only a person can check the Pip-Boy, VATS, the pause menu, scopes and workbenches; no test of ours sends input to the
game. Section 5 of `docs\port\CHANGES.md` lists what is known and open.

</details>

<details>
<summary><b>All about settings</b></summary>

Start the game as usual (the launcher or `Fallout4.exe`). Nothing has to be set: the module starts in its play
configuration (native Direct3D 12, ray-traced shadows and lights, DLSS quality with Ray Reconstruction or, without DLSS, FSR quality, HDR where the
display has it on, Reflex). Ray-traced reflections are off; the Display row "Reflections" switches them on.

- **Settings > Display** in the game shows our rows. Rows marked "(restart)" take effect at the next start. Choices
  are saved in `f4rhi.ini` beside `f4rhi.dll`; delete the file to return to the defaults.
- Every setting is also an environment variable of the same name (`F4RHI_DLSS=balanced`), which wins over the file.
  `docs\port\release_defaults.md` lists the defaults; `docs\port\integration_switches.md` and section 4 of
  `docs\port\CHANGES.md` list every switch.
- `F4RHI_DEFAULTS=0` starts with everything off; `F4RHI_MODE=dx11` runs the original renderer through the module.
- The first run compiles pipelines as things are first seen and stutters for it; they are kept in
  `f4rhi_pipelines.bin*` beside the executable for the next run.
- Set the game itself to borderless at your display's resolution.

</details>

## Who made this

This is a modified version of someone else's great work:

- **[theSchizz92/Fallout4-RT](https://github.com/theSchizz92/Fallout4-RT)**, by theSchizz92 and the f4rhi contributors, made the Direct3D 12 renderer, the ray
  tracing and everything else this version starts from.
- **[momusdigital/f4_decomp](https://github.com/momusdigital/f4_decomp)**, by momusdigital and the contributors named in `CREDITS.md`, rebuilt the game's source code,
  which made all of it possible.
- Claude Code significantly helped throughout.

Neither project is responsible for the changes made here.

**New in this version:** it builds without NVIDIA's software, has FSR upscaling with an Auto / DLSS / FSR setting, runs ray tracing faster on RX 7000 (RDNA 3) cards, has an optional
hook for FSR Ray Regeneration on RDNA 4 (**never run yet**), and can be built and installed on Linux. Details: `docs\port\fsr.md`, `docs\port\amd_rt.md`,
`devtools\linux\README.md`.

---

## For developers

Everything below is for people who want to read the code or build it themselves. Players can stop here.

<details>
<summary><b>What this is, technically</b></summary>

This tree is the [f4_decomp](https://github.com/momusdigital/f4_decomp) decompilation of Fallout 4 (at its commit
`00cee10bb6d00c76f442f3a86f49d6588ce77835`) with a new renderer back end. The game's Direct3D 11 calls are carried
out in Direct3D 12 by a module of our own (`f4rhi.dll`, source in `rhi\`), and on top of that:

- ray-traced sun shadows, lamp shadows, one bounce of indirect light and sun shafts (DXR 1.1 ray queries); metal
  reflections, which are off by default;
- DLSS Super Resolution and Ray Reconstruction, or AMD FSR upscaling, NVIDIA Reflex, HDR10 output;
- GGX highlights in the deferred lights;
- work against hitches: pooled video memory and acceleration structures, scene work off the main thread, a pipeline
  cache, shorter loads;
- fixes for running above 60 frames a second and under a render scale (timer, loading screens, Pip-Boy, pause menu,
  VATS, sun glare);
- our settings as rows in the game's own Settings > Display menu.

`docs\port\CHANGES.md` describes every change: what, how and why. `docs\release\RELEASE_NOTES_1.0.md` is the short
form: what 1.0 is, how to install it, the Display rows, known issues, how to go back.

**This repository is source only.** There are no game files, no executables, no shader bytecode and no third-party SDK files here. You
need your own copy of the game, and you build your own executable from it, or let the release's installer patch it. Read upstream's README
(`README_f4_decomp.md`) first: everything it says about what the decompilation is, and is not, applies here too.
Read `LICENSE-f4rhi.md` for what is licensed and what is not.

**State.** The original was developed and measured on one machine (RTX 5090, 3840 x 2160, Windows 11). The changes for AMD
cards were developed and measured on a Radeon RX 7900 XTX under Linux. Other hardware has not been tried.

</details>

<details>
<summary><b>What changed against f4_decomp</b></summary>

| Part | What |
|---|---|
| `rhi\` | the renderer module and its offline tests (new) |
| `devtools\` | build, test and shader tools (new) |
| `docs\` | the write-up and the design documents (new) |
| `include\f4rhi_*.h` | small headers the game side uses to reach the module (new) |
| `src\` | files of the game edited: each edit looks an export of `f4rhi.dll` up and does what the game did when the module or the export is missing |
| `build\units\` | unit lists: the addresses of the names those edits refer to |
| `README.md`, `LICENSE-f4rhi.md`, `.gitignore` | ours; upstream's README is `README_f4_decomp.md`, upstream's `LICENSE` is untouched |

With `f4rhi.dll` deleted from the game folder, the rebuilt executable is the game as it was, on Direct3D 11. The same
changes without the upstream source exist as a change set (made by `devtools\make_patchset.ps1`; its `MANIFEST.txt`
lists every path).

</details>

<details>
<summary><b>What you need to build it</b></summary>

Nothing in this list is supplied here; each is obtained from its owner under its own licence.

| What | Where from | Where it goes |
|---|---|---|
| **Fallout 4 for PC**, legally owned, and its **1.10.163 executable with plain code** | your own copy, as upstream's README describes. This repository does not supply the executable, any part of it, or any way to produce it. | the image is read by the build (`-Image`); it is never changed |
| **Windows 10 or 11, 64-bit**; a graphics card with DXR 1.1 for ray tracing; an NVIDIA RTX card for DLSS, Ray Reconstruction and Reflex; FSR upscaling for other cards. Minimum and recommended systems: `docs\port\system_requirements.md` | | |
| **Visual Studio 2022** with the C++ x64 tools and a Windows SDK that has `dxc.exe` and `fxc.exe` | Microsoft | installed |
| **Python 3.10+**, **7-Zip**, **Git** | | on the path |
| **Visual C++ 2012 Update 5** (and 2010, 2008, 2005 for a few files) | Microsoft's own packages, unpacked by upstream's `tools\get_vs2012.py` and its siblings | anywhere; set `F4_MSVC_ROOT`, `F4_MSVC2010_ROOT`, `F4_MSVC2008_ROOT`, `F4_MSVC2005_ROOT` |
| **f4_decomp_exe** at commit `c0adbd16c1ca681fd4d9cc7bfd938c6441591c36` (builds the executable; a separate project under its own terms) | `git clone https://github.com/momusdigital/f4_decomp_exe f4_decomp_exe-main` in the root of this tree, then `git -C f4_decomp_exe-main checkout c0adbd16c1ca681fd4d9cc7bfd938c6441591c36` | `f4_decomp_exe-main\` (ignored by git here; its `decomp` submodule is not needed) |
| **NVIDIA DLSS SDK** (optional; not needed for an AMD or Intel card): headers and the `nvsdk_ngx` library for the build; `nvngx_dlss.dll` and `nvngx_dlssd.dll` to run | NVIDIA (github.com/NVIDIA/DLSS), under the DLSS SDK licence | SDK folder: `rhi\build.ps1 -Dlss <folder>`; the two DLLs: beside `Fallout4.exe`. `-NoDlss` builds without the SDK: no DLSS, Ray Reconstruction or frame generation, everything else as it is |
| **AMD FSR SDK 2.4** (optional; upscaling without an NVIDIA card) | AMD (github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK), under its licence | SDK folder: `rhi\build.ps1 -Fsr <folder>`; its loader and upscaler DLLs: beside `f4rhi.dll`. `docs\port\fsr.md` |
| **NvAPI** (optional, for Reflex) | NVIDIA (github.com/NVIDIA/nvapi) | `rhi\build.ps1 -Nvapi <folder>`. Without it the module builds and reports Reflex unavailable. |
| **NRD** and **MathLib** (optional; an alternative denoiser that is off by default) | NVIDIA (github.com/NVIDIA-RTX) | `rhi\build.ps1 -Nrd -NrdSdk <folder> -NrdLib <folder>`; `rhi\rt\nrd\prepare.ps1` says how |
| **Direct3D 12 Agility SDK** | **not needed.** The renderer uses nothing newer than DXR 1.1, which Windows' own Direct3D 12 has. `devtools\add_d3d12_exports.py` exists only to load the debug layer from `<game folder>\D3D12\` on a development machine; do not run it on an executable you play with. | - |

RTXDI is not used by the build (the ReSTIR pass here is our own code).

</details>

<details>
<summary><b>Build</b></summary>

All commands from the root of the tree, in PowerShell. Several scripts have defaults that are the paths of the
machine they were written on; pass the parameters shown.

1. **The module.**

   ```powershell
   .\rhi\build.ps1 -Dlss <DLSS SDK folder> -Nvapi <NvAPI folder>     # -> rhi\out\f4rhi.dll
   ```

   The GGX step inside it (`rhi\lighting\make_table.ps1`) compiles our replacement shaders with `fxc` and needs no
   game files.

2. **The executable.**

   ```powershell
   powershell -File devtools\build_custom.ps1 -Image <your plain-code Fallout4.exe> -Worktree <a scratch folder that does not exist yet> -Base 00cee10bb6d00c76f442f3a86f49d6588ce77835
   ```

   `-Base` names the unedited upstream source the edits are measured against (in this tree: the upstream commit, the
   parent of the one commit that added our work). The scratch folder is reset and cleaned by the script every time:
   never point it at a folder with work in it. The result is `f4_decomp_exe-main\.local\Fallout4_custom.exe`. It
   contains the game's code: **never share it.**

3. **Optional: the DXIL shader package** (the game's shaders rebuilt with `dxc`; without it the game's own shaders are
   used and nothing else changes): `devtools\shaders\README.md`. Its output is made from your game data and stays on
   your machine.
4. **Optional, after installing: the grass file** for the Display row "Grass distance" (without it the grass keeps the
   game's own distance and nothing else changes). Close the game and run, once:

   ```powershell
   powershell -File devtools\build_grass.ps1 -Folder <your Fallout 4 folder>
   ```

   It opens the game in the background, visits the whole Commonwealth, writes `f4rhi_grass.bin` beside the executable
   and closes the game: about 10 minutes, several hundred MB at most. It loads no save and makes none. One file serves
   every distance in the menu; make it again only after installing a mod that changes grass or landscape. It is made
   from your game data: do not share it.

</details>

<details>
<summary><b>Install your own build</b></summary>

Copy into your Fallout 4 folder (keep a copy of the original `Fallout4.exe`):

| File | From |
|---|---|
| `Fallout4.exe` | `f4_decomp_exe-main\.local\Fallout4_custom.exe`, renamed |
| `f4rhi.dll` | `rhi\out\` |
| `nvngx_dlss.dll`, `nvngx_dlssd.dll` | the DLSS SDK (NVIDIA cards) |
| `amd_fidelityfx_loader_dx12.dll`, `amd_fidelityfx_upscaler_dx12.dll` | the FSR SDK, `Kits\FidelityFX\signedbin` (other cards) |
| `f4rhi_shaders.bin` | step 3, if you made it |
| `f4rhi_grass.bin` | step 4 writes it there |

To go back: put the original `Fallout4.exe` back and delete `f4rhi.dll`.

</details>

<details>
<summary><b>Tests</b></summary>

Offline, without the game: `rhi\test_native.ps1` (the Direct3D 11 layer), `rhi\rt\test\build.ps1 -Run` (the
ray-traced passes), `rhi\rt\test\build_rr.ps1 -Run` (Ray Reconstruction), and one script per feature folder. Several
need an NVIDIA card; some need files made from your game data in `.local\`.

</details>

## Licence

- Our work (`rhi\`, `devtools\`, `docs\`, `include\f4rhi_*.h`, our edits): MIT, `LICENSE-f4rhi.md`. Read its NOTICE.
- The f4_decomp source and tools: CC0 1.0 (`LICENSE`), as upstream states and with the limits upstream states: CC0
  grants no rights in Fallout 4, its code, its data, the libraries linked into it, or any trademark.
- `third_party\zlib-1.2.7`: the zlib licence.
- NVIDIA's SDKs, AMD's FSR SDK and its DLLs, Microsoft's compilers and SDKs, f4_decomp_exe: not included; theirs.

- Screenshots are of Fallout 4, a game by Bethesda; all rights in it are its owners'.

Fallout, Fallout 4, Bethesda and ZeniMax are trademarks of ZeniMax Media Inc. This project is not affiliated with or
endorsed by them. Takedown requests for the decompiled source go to upstream's contact in `README_f4_decomp.md`; for
what this project added, open an issue on the repository this tree is published in.
