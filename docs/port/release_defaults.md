# Release defaults: the play configuration without a batch file

## 1. What it is

During development `f4rhi.dll` did nothing unasked: every feature was an `F4RHI_*` environment variable set by a
batch file, or a line of `f4rhi.ini` beside the DLL. A game started by `Fallout4Launcher.exe` (no environment, and on
a fresh install no `f4rhi.ini`) would have run the two-device mode with every feature off.

For release the play configuration is built in:

- `rhi\options\options.h` holds it in two lists, and nowhere else: `PlayOptions` (options of the settings table) and
  `PlaySwitches` (switches that are read straight from the environment all over the module).
- `f4opt::StartDefaults()` runs first thing in `DllMain`. Table options get their play value as the last step of
  `f4opt::Env` (after the environment and `f4rhi.ini`, which still win). The other switches are written into the
  process environment where the variable is not set, so every existing read finds them; a variable that is set, even
  to nothing, is never touched.
- Precedence: live menu change -> environment -> `f4rhi.ini` -> play value -> the code's own default.
- `F4RHI_DEFAULTS=0` gives the development behaviour (unset = off). So does `F4RHI_MODE` set to anything but
  `native` (`dx11`, `on12`, or any other text for the two-device mode): those are comparison paths and nothing is
  switched on for them.
- Programs that compile the sources on their own (`test_native`, the `rt\test` programs, ...) never call
  `StartDefaults` and behave as before. Programs that load the real DLL set `F4RHI_DEFAULTS=0` themselves (section 5).
- The log's first lines say which of the two states is in effect, and the `options:` lines list every value with its
  source.

The DLL is loaded by the game with `LoadLibraryA("f4rhi.dll")` in `BSGraphics::CreateD3DAndSwapChain`
(`src\f4staging\f4blk_141d10000_7_f2.cpp`); no game-side code reads the environment (the game source files that know
of the DLL call exports of the DLL), so the defaults live in the DLL alone.

Many comments and design documents in this tree say a switch is "off by default" or "unset = off". They describe the
code's own default, which is what you get with `F4RHI_DEFAULTS=0` and in the offline tests. The two tables below say
what a normal start gets.

## 2. The switches

"Code default" is what the code does with nothing set and `F4RHI_DEFAULTS=0`.

### 2.1 Outside the options table (`PlaySwitches`)

| Switch | Code default | Play | Read at |
|---|---|---|---|
| `F4RHI_MODE` | two devices | `native` | `rhi\f4rhi.cpp` `F4RHI_CreateDeviceAndSwapChain` |
| `F4RHI_DXIL` | 0 | 1 | same function |
| `F4RHI_GODRAYS_PACK`, `_WARM`, `_DARK` | 0 | 1 | `rhi\sun\godrays.inl` `GodraysSwitch` |
| `F4RHI_GODRAYS_STRIDE` | not set | 4 | `rhi\sun\godrays.inl` |
| `F4RHI_BLASPOOL` | 0 | 1 | `rhi\f4rhi.cpp` `BlasPool::On` |
| `F4RHI_BLASRATE` | 512 | 64 | `rhi\f4rhi.cpp` |
| `F4RHI_READBATCH` | 0 | 1 | `rhi\f4rhi.cpp` |
| `F4RHI_FRAMETIME` | 0 | `0x801` | `rhi\f4rhi.cpp` `FrameTimeEnv`, in the initialiser of a global (`g_frameTimeFlags`), which runs before `DllMain`; `DllMain` reads it again after seeding |
| `F4RHI_MOVEKEEP` | 0 | 1 | `rhi\f4rhi.cpp` |
| `F4RHI_DLSS_RR_HEADROOM` | 0 | 1 | `rhi\f4rhi.cpp` `RrNative` (see below) |
| `F4RHI_OPTIONS_INGAME` | 0 | 1 | `rhi\options\options_glue.inl` `IngameAsked` |
| `F4RHI_LODCASTERS` | 0 | 1 | `rhi\f4rhi.cpp` `LodCastersMode` |
| `F4RHI_LODCASTERS_TREES` | unset (-1) | 1 | `rhi\f4rhi.cpp` `LodTreesMode` |
| `F4RHI_MENUSCALE` | 0 | 1 | `rhi\dlss\menu_scale.inl` |
| `F4RHI_UMBRA_NOSHADOW` | 0 | 1 | `rhi\hitch\umbra_query.inl` |
| `F4RHI_UMBRA_JOBS` | 0 (the game's 4) | 6 | `rhi\hitch\umbra_query.inl` |
| `F4RHI_DXIL_RT` | 0 | 1 | `rhi\native`: the water shaders of the package |
| `F4RHI_WATER`, `_GLINT`, `_GUIDES` | 0 / 1 / 1 | 1 / 0 / 0 | `docs\port\water.md` |
| `F4RHI_TEX_THREADS` | 0 | 4 | `rhi\hitch\tex_ahead.inl` `Threads` |

Not in the list on purpose:

- `F4RHI_ADAPTER`: unset or `auto` = Windows' high-performance adapter (section 4); `game` = the game's choice; other
  text = part of an adapter name. No vendor name is built in.
- `F4RHI_KEYS`: the development keys (numpad keys that step through comparison sets and debug views) are **off** when
  the play configuration is built in and on otherwise; `F4RHI_KEYS=1` or `0` says so explicitly.

`F4RHI_FRAMETIME=0x801` is not a logging switch. It is two behaviour bits read by the game through the export
`F4RHI_FrameTimeFlags` (`include\f4rhi_frametime.h`): bit 0, the game's timer takes its delta from the performance
counter with a 1 ms floor; bits 8-15 = 8, the loading-screen loop sleeps 8 ms after each of its frames.

`F4RHI_DLSS_RR_HEADROOM=1` keeps highlights above paper white through Ray Reconstruction under HDR output
(`CHANGES.md` 3.10). It is read in one place, the Ray Reconstruction call, and acts only when HDR output is on and
the display's peak is above paper white (`headroom && HdrOutOn() && g_out.peak > g_out.paper`); otherwise the
headroom handed on stays 1, and the shader's two round-trip passes take their old branch (`g_headroom > 1` is false).
Those passes run only when Ray Reconstruction linearizes tone-mapped colour, so the switch does nothing without Ray
Reconstruction, without HDR output, under `F4RHI_DLSS_HDR=1` or under `F4RHI_DLSS_RR_RAW=1`. Checked in the
game on 2026-12-25: one launch with `F4RHI_HDR=0` and one with `F4RHI_DLSS_RR=0` log no headroom and draw a sound picture.

### 2.2 In the options table (`PlayOptions`)

All read through `f4opt::Env` (directly or by `EnvIs`).

| Switch | Code default | Play |
|---|---|---|
| `F4RHI_UPSCALER` | `auto` | `auto` (DLSS where it runs, else FSR: `fsr.md`) |
| `F4RHI_MONITOR` | `auto` | `auto` (the window stays where the game puts it) |
| `F4RHI_DLSS` | 0 | `quality` |
| `F4RHI_DLSS_RR` | 0 | 1 |
| `F4RHI_HDR` | 0 | 1 |
| `F4RHI_SHADOWS` | 0 | 1 |
| `F4RHI_SOFTSHADOWS` | 0 | 1 |
| `F4RHI_SUNCASCADES` | 0 | 95 |
| `F4RHI_CASTERS` | 0 | 1 |
| `F4RHI_CONTACTSHADOWS` | 0 | 1 |
| `F4RHI_GI` | 0 | 1 |
| `F4RHI_GODRAYS` | 0 | 1 |
| `F4RHI_GODRAYS_SCALE` | 1 | 20 |
| `F4RHI_GGX` | 0 | 1 |
| `F4RHI_LIGHTSHADOWS` | 0 | 1 |
| `F4RHI_LIGHTFILL` | 3 | 2 |
| `F4RHI_LIGHTFILL_SCALE` | 0.25 | 0.5 |
| `F4RHI_LIGHTSHADOWS_SHADE` | 64 | 40 |
| `F4RHI_PIPBOYLIGHT_MODE` | 0 | 1 (shadows) |
| `F4RHI_REFLEX` | 0 | 1 |
| `F4RHI_WAVES` | 0 | 1 |
| `F4RHI_FOG_BRIGHT` | 1 | 0.6 |
| `F4RHI_FOG_FAR` | 1 | 0.12 |
| `F4RHI_FOV_FIRST`, `_HANDS`, `_THIRD` | unset | unset (the game's own field of view) |
| `F4RHI_AIR` | 0 | 0 (offered in the menu as "Ground fog") |
| `F4RHI_GRASS_FAR` | 0 | 0 (offered in the menu as "Grass distance"; needs `f4rhi_grass.bin`) |
| `F4RHI_SMOOTH` | 0 | 1 |
| `F4RHI_RELEASEMS` | 0 | 1 |
| `F4RHI_PLACED` | 0 | 2 |
| `F4RHI_LOADHOLD` | 0 | 5 |
| `F4RHI_LOADSCALE`, `F4RHI_PIPBOYSCALE`, `F4RHI_POSTSCALE`, `F4RHI_FLARESCALE` | 0 | 1 |

Left at the code's defaults: `F4RHI_RTREFLECT` (0: reflections are shelved, `CHANGES.md` 3.7; the Display menu
still offers Off / On / Lite (metal), and no companion switch of the lite profile is or was in either list),
`F4RHI_CASTER_RANGE` (10000), `F4RHI_PLAYERSHADOW`, `F4RHI_AO`, `F4RHI_RTTRANSMIT`, `F4RHI_FPSCAP`, `F4RHI_REFLEXFPS`, the HDR paper-white and peak
sliders.

Also off and in neither list: `F4RHI_DLSS_RR_FIREFLY`, `F4RHI_DLSS_RR_KNEE`, `F4RHI_DLSS_RR_DUMP`,
`F4RHI_RTREFLECT_STEADY`, `F4RHI_RTREFLECT_SOFTGATE`.

`PlayOptions` has 29 entries and `PlaySwitches` 23 (the store's `seeded` array holds 32).

The table has 35 rows; 20 of them are handed to the game's Settings > Display menu. The row "Ambient occlusion
(ray-traced)" is `F4RHI_AO`; "Contact shadows" is `F4RHI_CONTACTSHADOWS`. The GGX row offers Off and On in the menu;
its third value (`F4RHI_GGX=2`, a comparison mode for development) can only be set by hand.

### 2.3 Diagnostics: all off

`F4RHI_BACKGROUND`, `F4RHI_ALWAYSACTIVE`, `F4RHI_CONSOLE*`, `F4RHI_VIEW`, every `*_DEBUG` and `*_LOG`, `F4RHI_HITCH`,
`F4RHI_FRAMELIST`, `F4RHI_FRAMESHOTS`, `F4RHI_SCENECHECK`, `F4RHI_GEOCHECK`, `F4RHI_GPUPROF`, `F4RHI_D3D12_DEBUG`,
`F4RHI_LOADPROF` are in neither list and stay off unless set. `F4RHI_TEST_NATIVEFAIL=1` (test only) treats native
mode as failed, to try the Direct3D 11 fallback.

`f4rhi.log` is always written beside the DLL and overwritten at each start.

## 3. Where files are found

| File | Found by |
|---|---|
| `f4rhi.dll` | `LoadLibraryA("f4rhi.dll")`: Windows looks in the executable's folder first |
| `f4rhi.ini`, `f4rhi.log` | beside the DLL |
| `f4rhi_shaders.bin`, `f4rhi_pipelines.bin*`, `f4rhi_lightclass.txt` (optional lamp list) | beside the executable |
| NGX's own log folder | beside the executable |
| `nvngx_dlss.dll`, `nvngx_dlssd.dll` | NVIDIA's loader; the application path handed to NGX is the executable's folder |
| `f4rhi_frames.txt` (`F4RHI_FRAMELIST=1`), `f4rhi_shots\mask*.bmp` (`F4RHI_MASKSHOT=1`) | working directory (diagnostics only) |

Nothing a normal run needs depends on the working directory.

## 4. A machine that lacks something

Read from the code; not run on such machines. The first case was forced once on a machine that has Direct3D 12
(`F4RHI_TEST_NATIVEFAIL=1`, unattended, 2026-12-25): the defaults were taken back and the game came up drawing on Direct3D 11.
The message box and play beyond the start-up were not seen.

| Case | What happens |
|---|---|
| No Direct3D 12 device, or the swap chain fails | The play defaults are taken back (`f4opt::StopDefaults`), `F4RHI_MODE` becomes `dx11` and the game runs on plain Direct3D 11. The log says why in a sentence, and one message box says the same, once per install (remembered as `F4RHI_NOTICE_NATIVE=1` in `f4rhi.ini`; never under `F4RHI_BACKGROUND`). Limits: values in an existing `f4rhi.ini` stay asked; if the flip-model swap chain had already been made on the window before the failure, Direct3D 11 may be refused it. |
| Card without DXR 1.1 | The ray view fails once and is not retried; the scene is switched off. Sun shadows, lamp shadows, indirect light, reflections and sun shafts are the game's own. Log only, no box. The game's tiled lighting stays held off under `F4RHI_LIGHTSHADOWS=1` (a cost, not a wrong picture). |
| No `nvngx_dlss.dll`, or not an NVIDIA card | `DLSS: NGX init failed` in the log, the game's TAA runs, no render scale is applied. A DLSS failure later in the run still leaves the scale on. |
| No `nvngx_dlssd.dll` (Ray Reconstruction) | Super Resolution with our own denoisers. |
| `F4RHI_HDR=1`, display without HDR or Windows HDR off | `HDR output: off: ...`; SDR. |
| `F4RHI_REFLEX=1` without an NVIDIA driver, or a build without NvAPI | `reflex: not available`; nothing else. |
| `f4rhi_shaders.bin` missing | the game's own shaders. |
| Pipeline cache missing, stale, or from another card or driver | started again, one log line; the first run compiles pipelines as they are met. |
| Two adapters | `IDXGIFactory6::EnumAdapterByGpuPreference(HIGH_PERFORMANCE)`, software adapters refused; the log names the adapter taken. |

## 5. Tests and tools

Unaffected, because they compile the sources themselves and never call `StartDefaults`: `rhi\test_native.ps1`, every
`rhi\rt\test\build*.ps1`, `rhi\hdr\test`, `rhi\dlss\test`, `rhi\lighting\test`, `rhi\dxil_test`, `rhi\fwd\test`,
`rhi\fg\test`, `rhi\cull\test`, `rhi\mv\test`, `rhi\options\test\run.ps1`, the bench programs.

These load the real DLL and set `F4RHI_DEFAULTS=0` unless the caller set it:

| Entry point | Why |
|---|---|
| `rhi\test_harness.cpp` (`f4rhi_test.exe`) | expects two-device mode with nothing set |
| `rhi\hitch\test\hitch_test.cpp` | its configurations are defined by what is unset |
| `rhi\options\test\dll_test.cpp` | switches soft shadows on from "off" and expects "saved for a restart" |
| `devtools\run_game_test.ps1` (and through it `native_run.ps1`, `load_test.ps1`) | every A/B launch names its switches and means "the rest off". To launch the built-in defaults: `-Env @{ F4RHI_DEFAULTS = '1' }` and nothing else |

One unattended launch checked the defaults themselves (2026-12-25, `F4RHI_DEFAULTS=1`, no `f4rhi.ini`: all 35
options and 18 switches as listed here). No offline test does. A second pass of `dll_test` without `F4RHI_DEFAULTS=0` that checks
`F4RHI_OptionGet` of `F4RHI_SHADOWS` is `1` with source 0, and that an `f4rhi.ini` line still wins, would do it.
