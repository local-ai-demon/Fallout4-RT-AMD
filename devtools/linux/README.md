# Building f4rhi.dll on Linux

Builds the renderer module and its offline tests with clang-cl and dxc in a container. It does not build `Fallout4.exe`.
Used on Fedora 45 with Podman.

Nothing third-party is included. Make a toolchain folder next to this repository; each item has its owner's licence:

| Folder | What |
|---|---|
| `sdk/crt`, `sdk/sdk` | Microsoft's C++ runtime and Windows SDK headers and libraries, x64, in the layout `xwin splat` makes |
| `dxc_linux` | Microsoft's DirectXShaderCompiler for Linux (`bin/dxc`, `lib`) |
| `fxc` | `fxc.exe` and `d3dcompiler_47.dll` from the Windows SDK, for the GGX table |
| `fsrsdk` | AMD's FidelityFX SDK 2.4 |

With `<parent>` the folder that holds both this repository (`Fallout4-RT-AMD`) and `toolchain`:

    podman build -t f4rt-build Fallout4-RT-AMD/devtools/linux
    podman run --rm -v <parent>:/w:z f4rt-build python3 -I /w/Fallout4-RT-AMD/devtools/linux/ggx_table.py /w/Fallout4-RT-AMD /w/toolchain
    podman run --rm -v <parent>:/w:z f4rt-build python3 -I /w/Fallout4-RT-AMD/devtools/linux/build_linux.py /w/Fallout4-RT-AMD /w/toolchain

The result is `rhi/out/f4rhi.dll`, without DLSS, Reflex and NRD.
