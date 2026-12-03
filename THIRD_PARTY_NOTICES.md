# Third-party notices

Only the binaries built from this repository's own source code are signed:
`ww2.exe`, `ww2net.dll`, `ww2gfx.dll`.

All third-party files listed below are included **unmodified and unsigned** in
the distribution package, as upstream open-source components. The project does
not hold signing keys for them and does not claim authorship.

| File | Project | Version | License | Source |
|---|---|---|---|---|
| `glew32.dll` | GLEW | `<填版本>` | BSD / MIT | `<填下载 URL>` |
| `glfw3.dll` | GLFW | `<填版本>` | zlib/libpng | `<填下载 URL>` |
| `fallback/opengl32.dll` | Mesa3D (software rasterizer, llvmpipe) | `<填版本>` | MIT | `<填下载 URL>` |
| `fallback/libglapi.dll`（若有） | Mesa3D | `<填版本>` | MIT | 同上 |
| `ReShade.ini`, `ReShadePreset.ini`, `WW2Preset.ini` | ReShade 配置文本 | `<填版本>` | `<填许可>` | `<填 URL>` |
| `glew.h` | GLEW | — | 见文件头 | 见文件头 |
| `glfw3.h`, `glfw3native.h` | GLFW | — | zlib/libpng，见文件头 | 见文件头 |
| `stb_image.h` | stb | — | Public Domain / MIT，见文件头 | 见文件头 |

**SHA-256 of `fallback/opengl32.dll`:** `<待填 —— 见「先读我.md」里的命令，把结果发我即可>`

Mesa 与 LLVM 的许可文本请一并放进 `third_party/opengl-fallback/licenses/`。

## ⚠️ 关于 `opengl32.dll` 的必查项

这个文件**必须**是 Mesa3D / llvmpipe 的开源软件渲染构建。请在提交申请前跑：

```bash
strings third_party/opengl-fallback/opengl32.dll | grep -iE "mesa|llvmpipe|gallium" | head
sha256sum third_party/opengl-fallback/opengl32.dll
```

若输出里**没有** `Mesa` / `llvmpipe` / `gallium` 字样，说明它是闭源驱动或来历不明的构建，**不能**随签名包分发：请换成 Mesa 官方构建，或不随包提供、改为启动时提示用户安装显卡驱动。

## Why `opengl32.dll` is bundled

部分目标机器（未安装厂商显卡驱动的老式电脑、虚拟机、远程桌面会话）只暴露微软的 OpenGL 1.1 实现，游戏会在启动时崩溃。随包提供的 Mesa 软件渲染实现用于在这类环境下以 CPU 渲染方式兜底。

- 它**不是** Windows 系统组件，也不是从 `C:\Windows\System32` 拷出的文件
- 它放在独立的 `fallback/` 子目录，不与 `ww2.exe` 同目录
- 只在正常 OpenGL 初始化失败后才加载
- **绝不**复制进系统目录、绝不注册到系统、绝不修改注册表、防火墙、路由器或任何全局设置
- 它是渲染兼容组件，不是安全、诊断或网络扫描工具

## 不含在分发包内的组件

`ww2_hub.exe` 是独立部署的服务端对战中继组件，**不随玩家客户端包分发**，不由本仓库的 CI 构建，也不在本项目的签名范围内。本通知文件仅覆盖 Releases 页面提供的客户端包。
