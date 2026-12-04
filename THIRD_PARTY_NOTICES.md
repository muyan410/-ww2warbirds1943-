# Third-party notices

Only the binaries built from this repository's own source code are signed:
`ww2.exe`, `ww2net.dll`, `ww2gfx.dll`.

All third-party files listed below are included **unmodified and unsigned** in
the distribution package, as upstream open-source components. The project does
not hold signing keys for them and does not claim authorship.

The same client package is published at
https://ww2warbirds1943.com/ and at
https://github.com/muyan410/-ww2warbirds1943-/releases . This notice covers
both distribution channels.

| File | Project | Version | License | Source |
|---|---|---|---|---|
| `glew32.dll` | GLEW | 2.3.1 | BSD / MIT | [glew-2.3.1](https://github.com/nigels-com/glew/releases/tag/glew-2.3.1) |
| `glfw3.dll` | GLFW | 3.5.1 | zlib/libpng | [glfw-3.5.1.bin.WIN64.zip](https://github.com/glfw/glfw/releases/download/3.5.1/glfw-3.5.1.bin.WIN64.zip) |
| `fallback/opengl32.dll` | Mesa3D (mesa-dist-win 26.2.7, llvmpipe software rasterizer) | 26.2.7 | MIT | [mesa3d-26.2.7-release-msvc.7z](https://github.com/pal1000/mesa-dist-win/releases/download/26.2.7/mesa3d-26.2.7-release-msvc.7z) |
| `glfw3.h`, `glfw3native.h` | GLFW | — | zlib/libpng，见文件头 | 见文件头 |
| `glew.h` | GLEW | — | BSD / MIT，见文件头 | 见文件头 |
| `stb_image.h` | stb (Sean Barrett) | — | Public Domain / MIT，见文件头 | 见文件头 |

**SHA-256 of `fallback/opengl32.dll`:** `0cee63f9c9f13f3ac909c5b4903f4dbb4b719a7ab3b4f13b0deaf83c814b94f7`

## Mesa fallback: verify the companion DLLs

Since Mesa 21.3.0, `opengl32.dll` is only a WGL loader; the desktop OpenGL
software driver (llvmpipe / softpipe) lives in `libgallium_wgl.dll`. The
mesa-dist-win release packages may also ship `dxil.dll`, a binary
redistributable originating from the Windows SDK / DirectX Shader Compiler,
which carries its own redistribution terms. `libglapi.dll` was removed in
25.0.0 and is not required by 26.2.7.

**Check the contents of `fallback/`.** If any companion DLL is shipped, it must
be added to the table above with its own licence and source. The Mesa3D and
LLVM licence texts, plus any bundled upstream licence files, must be placed in
`third_party/opengl-fallback/licenses/` and shipped with the package.

## Project configuration files (not third-party binaries)

`ReShade.ini`, `ReShadePreset.ini` and `WW2Preset.ini` are plain-text preset
files authored for this project. They contain no executable code and are not
third-party binaries, so they are not listed as upstream components above.

ReShade itself (crosire / Patrick Mours) is released under **BSD 3-Clause**, and
its upstream guidance is to share only `*.ini` presets rather than redistribute
injector binaries or shader archives. No ReShade binary is shipped in the
client package. If one is added in a future release, it must be listed in the
table above with its source and full BSD 3-Clause notice.

## Why `opengl32.dll` is bundled

部分目标机器（未安装厂商显卡驱动的老式电脑、虚拟机、远程桌面会话）只暴露微软的 OpenGL 1.1 实现，游戏会在启动时崩溃。随包提供的 Mesa 软件渲染实现用于在这类环境下以 CPU 渲染方式兜底。

- 它**不是** Windows 系统组件，也不是从 `C:\Windows\System32` 拷出的文件
- 它放在独立的 `fallback/` 子目录，不与 `ww2.exe` 同目录
- 只在正常 OpenGL 初始化失败后才加载
- **绝不**复制进系统目录、绝不注册到系统、绝不修改注册表、防火墙、路由器或任何全局设置
- 它是渲染兼容组件，不是安全、诊断或网络扫描工具

## Not included in the client package

`ww2_hub.exe` 是独立部署的服务端对战中继组件，**不随玩家客户端包分发**，不由本仓库的 CI 构建，也不在本项目的签名范围内。
