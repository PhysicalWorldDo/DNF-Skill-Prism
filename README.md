# 技能染色工坊 · DNF Skill Prism

作者：**物理世界的欺骗** · [哔哩哔哩](https://space.bilibili.com/492488982)

[下载 Windows 成品](https://github.com/PhysicalWorldDo/DNF-Skill-Prism/releases/latest) · [版本 1.2.1](https://github.com/PhysicalWorldDo/DNF-Skill-Prism/releases/tag/v1.2.1)

## 成品

技能原始效果与染色效果按同一条 REP 时间线同步预览。支持颜色、渐变与叠加调整，106 套内置配色、自定义配色永久保存、跨技能复用、方案保存与 NPK 补丁导出。

1.2.1 同步国服 12 月 24 日的技能与图标，新增 15 个技能，补齐魔枪士四个转职的后跳。支持按 VP 技能名或录像文件名搜索。预览和批量处理均优先使用同职业、同版本的 `_CN.rep`，缺少时使用对应普通录像。部分技能没有独立录像。

本版改进了 REP 1.9 文本、旧版录像指令和调色板别名的兼容性。部分录像仍会显示“REP 有限兼容模式”。

1.2.0 支持 BC7、BC7Prep 和 Oodle 贴图解码，适用于 REP 预览、素材缩略图和 NPK 补丁导出。Oodle 使用所选客户端目录下的 `oo2core_9_win64.dll`。

1.1.6 修复批量配色确认窗口的摘要，分别显示实际染色方式与配色名称、已修改状态。“原始像素”模式完整保留原像素，跳过亮度、透明度和纹理叠加。导出窗口新增“导出未染色技能”，按当前技能或批量所选范围生成未染色 NPK，无需先应用配色，也不改变工作台中的方案。原始像素取自当前加载的素材，不会自动移除客户端中已有的有效补丁。

保留 1.1.5 的多调色板 IMG 导出、旧武器调色板与 2x 资源兼容、素材全选/取消及 Shift 连续选择，以及国服录像兼容修复。

技能自动关联仅扫描所选客户端的 `Replay/SkillReplay`，按职业和原版／VP1／VP2 匹配；缺少该目录时会明确提示。已包含 1.1.3 的黑暗武士 `DrawSword` 录像误匹配修复。

支持“全选本职业 / 取消全选”切换，不受搜索和筛选影响；可逐项调整批量范围。播放速度支持 0.25–4 倍，便于查看技能细节。

下载 Release 中的 `DNFSkillPrism-v1.2.1-win-x64.zip`，完整解压后运行 `dnf_skill_prism.exe`。要求 Windows 10/11 x64、Microsoft Edge WebView2 Runtime，以及自行准备的游戏客户端。请保留 EXE 旁的 `resources` 文件夹。

原始客户端只读。共享素材修改会影响所有使用它的技能。多调色板 IMG 支持染色与补丁导出，保留调色板编号、帧链接和偏移。空间特效结果超出 V6 的 256 组索引颜色时会提示调整参数，不做有损替换。

1.1.2 还修复了部分 IMG 解压数据尾部存在额外内容时的读取失败。资源读取器会在补丁 IMG 读取失败、像素解码失败或缺少所需帧时，自动改读同路径客户端原始 IMG；同一资源索引下的预览和导出共用回退结果，同包内其他有效 IMG 继续使用。

## 仓库范围

本仓库仅公开原生核心源码：染色算法与参数序列化、不可变方案快照、IMG 读取与烘焙、NPK 补丁写入、REP 协议与资源读取、技能录像匹配、自定义预设持久化，以及核心回归测试。

**整套桌面界面实现不公开。** 仓库不包含 HTML/CSS/JavaScript、界面皮肤与素材、WebView 宿主、桌面窗口、教程和批量操作的桌面集成、客户端资源、私有技能数据库和本地开发历史。成品中的界面作为程序资源内嵌分发。

本仓库可以编译核心静态库并运行测试，**无法据此构建完整桌面软件**。需要使用软件时请下载 Release。

## 编译核心库

依赖：Windows x64、CMake 3.20+、支持 C++20 的编译器、zlib、nlohmann/json。无需 UI、WebView2 SDK、SkillImgDb.dll、FFmpeg、客户端或私有工程。

验证环境为 LLVM MinGW 20260616 UCRT、zlib 1.2.11、nlohmann/json 3.12.0。将 LLVM MinGW 的 `bin` 加入 PATH，准备 zlib 头文件和静态库，以及包含 `nlohmann/json.hpp` 的目录，然后运行：

```powershell
cmake -S . -B build -G "MinGW Makefiles" `
  -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ `
  -DZLIB_INCLUDE_DIR=C:/deps/zlib -DZLIB_LIBRARY=C:/deps/zlib/libz.a `
  -DPRISM_JSON_INCLUDE=C:/deps/json/include
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

依赖官方来源：[LLVM MinGW](https://github.com/mstorsjo/llvm-mingw/releases/tag/20260616)、[zlib](https://github.com/madler/zlib/tree/v1.2.11)、[nlohmann/json](https://github.com/nlohmann/json/releases/tag/v3.12.0)。源码库不附带工具链或预编译依赖。

产物为 `prism_core`、`dnflib` 静态库与两个测试程序。从 `native/prism_core.hpp` 的 `ColorSettings`、`recolor`、`bakeImg`、`DyeSnapshot`、`writePatch` 开始阅读；预设存储位于 `native/preset_store.hpp`。

核心头文件中保留了桌面集成所用的 `SkillDatabase` 类型声明，但本仓库不提供其私有数据库实现。REP 目录扫描可使用接收外部名称映射路径的 `Catalog` 构造函数；无参构造函数依赖成品内嵌的技能名称资源。

## 许可与来源

项目尚未指定通用开源许可证。核心源码公开不表示私有界面或成品的实现一并开放授权。第三方代码保留各自原始许可；参见 `THIRD_PARTY_NOTICES.txt` 和相应源文件中的声明。客户端及游戏资源的权利属于相应权利人。
