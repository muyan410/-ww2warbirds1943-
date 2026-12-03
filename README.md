# 第二次世界大战战机 1943 / WW2Warbirds1943

一个用 C + OpenGL 写的二战空战飞行射击游戏，支持单机游玩，也可以让两名玩家进入同一战场对战。

程序使用 GLFW 创建窗口、GLEW 加载 OpenGL 扩展、stb_image 读取贴图。渲染与网络相关模块分别是 `ww2gfx.c` 和 `ww2net.c`，主程序是 `ww2.c`。

## 玩法与操作

| 操作 | 按键 |
|---|---|
| 飞行 | `W` `A` `S` `D` |
| 方向 / 视角 | 鼠标 |
| 开火 | 鼠标左键 |
| 望远镜 | `Shift` |
| 退出 | `Esc` |

游戏介绍、截图与下载：见 [游戏官网](https://ww2warbirds1943.com/)。

## 联机（可选，不联机也能玩）

1. 玩家 A 选择一个服务器节点后连接（欧洲服、亚太服、中国服、香港服）
2. 玩家 B 连接**同一个**节点
3. 双方点「开始游戏」，一起进入战场
4. 任何一方都可以随时断开连接

联机模式下，客户端会连接官方服务器进行账号匹配、对战数据同步与防作弊验证；单机部分不需要联网。具体收集内容、服务器节点与本地文件说明见 [PRIVACY.md](PRIVACY.md)，官网也有 [隐私政策](https://ww2warbirds1943.com/privacy.html) 页面。

## 构建

依赖：MinGW-w64 GCC、GLFW 3、GLEW、OpenGL、Windows SDK 的 `windres`。

双击 `build.bat`（或在 Git Bash 里运行）即可，产物是根目录的：

- `ww2.exe`
- `ww2net.dll`
- `ww2gfx.dll`

第三方 DLL 不会被重新编译。GitHub Actions 的构建任务会自动把仓库里的第三方 DLL 归位后再编译。

## 兼容性：老机器 / 没装显卡驱动的电脑

这类机器常常只有微软的 OpenGL 1.1 实现，游戏启动会崩。分发包的 `fallback/` 里放了一份 Mesa 软件渲染的 `opengl32.dll` 作为兜底，**只在正常初始化失败后才加载**，不会复制进 `C:\Windows\System32`，不改注册表，也不改任何全局设置。来源与许可见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。

## 下载

- [游戏官网](https://ww2warbirds1943.com/)（已发布 v1.0.0 / v1.0.1 Windows x64 客户端包）
- [GitHub Releases](../../releases)

在 SignPath 申请获批之前，所有版本都是未签名的，浏览器或 Windows SmartScreen 可能提示风险，这是正常的。签名通过后，发布者将显示为 **SignPath Foundation**。

## 许可

MIT，见 [LICENSE](LICENSE)。

## Code signing policy

见 [CODE_SIGNING_POLICY.md](CODE_SIGNING_POLICY.md)。

Free code signing provided by SignPath.io, certificate by SignPath Foundation.
