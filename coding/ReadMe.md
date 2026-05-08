# 拯救苹果游戏 (TypingGame)

一个基于 Qt 的打字练习游戏，玩家需要在苹果掉落时按下对应的字母键来消除苹果。

## 项目简介

这是一个使用 Qt 5.x 框架开发的打字练习游戏。游戏采用 MVC（Model-View-Controller）架构，通过让玩家消除下落的苹果来练习打字速度和准确性。

### 核心特性

- **标准模式**：从 Level 1 到 Level 10 的难度递进
- **自定义模式**：可自定义速度、最大苹果数、目标分数等
- **实时音效反馈**：成功、失败、通关等音效
- **游戏设置**：可调整难度参数
- **完整的测试体系**：单元测试 + 命令行测试

## 项目结构

```
KDevelop-Train/
├── Coding/
│   ├── mui/                     # 多语言翻译资源（预留）
│   ├── res/                     # 游戏资源文件
│   │   ├── photo/               # 图片资源
│   │   │   ├── apple.png        # 苹果图标
│   │   │   ├── apple_s.png      # 苹果小图标
│   │   │   ├── background.png   # 游戏背景
│   │   │   ├── background1.png  # 备用背景
│   │   │   ├── saveapple.png    # 游戏标题图
│   │   │   ├── spaceshooter.jpg # SpaceBattle 背景
│   │   │   └── spaceshooter.png # SpaceBattle 图标
│   │   └── sounds/              # 音效资源
│   │       ├── backgroundloop.wav  # 背景音乐
│   │       ├── hit.wav             # 成功消除音效
│   │       ├── miss.wav            # 漏掉音效
│   │       ├── success.wav         # 通关成功音效
│   │       └── failure.wav         # 通关失败音效
│   ├── script/                  # 构建脚本与文档
│   │   ├── build.bat            # 项目构建脚本
│   │   ├── run_tests.bat        # 测试运行脚本
│   │   ├── 操作手册.docx
│   │   ├── 西北大学_刘守炜_拯救苹果项目.docx
│   │   └── 质量检查.docx
│   ├── skills/                  # AI 技能包（预留）
│   ├── src/                     # C++ 源代码
│   │   ├── Common/              # 公共组件
│   │   │   ├── GameBaseWidget.cpp/h
│   │   │   └── ResourceManager.cpp/h  # 资源管理器
│   │   ├── Games/
│   │   │   └── SaveApple/       # 拯救苹果游戏模块
│   │   │       ├── Controller/
│   │   │       │   └── SaveAppleController.cpp/h
│   │   │       ├── Model/
│   │   │       │   ├── Apple.h  # 苹果数据结构
│   │   │       │   └── SaveAppleModel.cpp/h  # 游戏核心逻辑
│   │   │       ├── View/
│   │   │       │   └── SaveAppleView.cpp/h
│   │   │       ├── LevelResultDialog.cpp/h
│   │   │       └── SettingsDialog.cpp/h
│   │   ├── tests/               # 单元测试
│   │   │   ├── CMakeLists.txt
│   │   │   └── test_save_apple_model.cpp  # Google Test 测试用例
│   │   ├── main.cpp             # 主程序入口
│   │   ├── console_test_main.cpp  # 命令行测试入口
│   │   ├── TypingGame.cpp/h     # 主窗口类
│   │   ├── TypingGame.qrc       # Qt 资源文件
│   │   ├── qt.cmake             # Qt 配置
│   │   └── CMakeLists.txt       # 子项目 CMake 配置
│   ├── CMakeLists.txt           # 根项目 CMake 配置
│   ├── ReadMe.md                # 本文件
│   └── .gitignore
└── build/                       # 编译输出目录
    ├── Debug/
    └── Release/
```

## 依赖环境

### 必需软件

1. **Qt 5.x** - 图形界面框架
   - 推荐使用 vcpkg 安装：`vcpkg install qt5:x64-windows`
   - 或者从 [Qt 官网](https://www.qt.io/) 下载安装

2. **vcpkg** - 包管理器
   - 安装路径：`D:\thirdparty_install\vcpkg`
   - 用于管理依赖库

3. **Visual Studio 2022** - C++ 编译器
   - 包含 MSVC 编译器

4. **CMake** - 构建工具
   - 版本 3.15 或以上

5. **Google Test** - 单元测试框架（可选）
   - 使用 vcpkg 安装：`vcpkg install gtest:x64-windows`

### 构建环境

- 操作系统：Windows 10/11
- 编译器：MSVC 2022 (Visual Studio 17)
- 构建系统：CMake + Ninja / MSBuild
- 架构：x64

## 构建说明

### 使用构建脚本（推荐）

1. 打开命令提示符或 PowerShell
2. 进入项目脚本目录：
   ```
   cd D:\wps-homework\KDevelop-Train\Coding\script
   ```
3. 运行构建脚本：
   ```
   build.bat
   ```

构建脚本会自动完成以下步骤：
- [1/4] 配置 CMake 项目
- [2/4] 编译 Release 版本
- [3/4] 使用 windeployqt 部署 Qt 依赖
- [4/4] 复制平台插件

构建输出目录：`D:\wps-homework\KDevelop-Train\build\src\Release\`

### 手动构建

如果需要手动构建，按以下步骤：

```bash
# 创建构建目录
cd D:\wps-homework\KDevelop-Train
mkdir build
cd build

# 配置 CMake
cmake ..\Coding -G "Visual Studio 17 2022" -A x64 ^
    -DCMAKE_PREFIX_PATH="D:\thirdparty_install\vcpkg\installed\x64-windows" ^
    -DCMAKE_TOOLCHAIN_FILE="D:\thirdparty_install\vcpkg\scripts\buildsystems\vcpkg.cmake"

# 编译
cmake --build . --config Release

# 部署 Qt 依赖
cd src\Release
D:\thirdparty_install\vcpkg\installed\x64-windows\tools\qt5\bin\windeployqt.exe --no-translations --no-compiler-runtime TypingGame.exe
```

## 运行说明

### 运行主游戏

```
D:\wps-homework\KDevelop-Train\build\src\Release\TypingGame.exe
```

### 运行命令行测试

```powershell
$env:PATH = "D:\thirdparty_install\vcpkg\installed\x64-windows\bin;" + $env:PATH
D:\wps-homework\KDevelop-Train\build\src\Release\TypingGameConsole.exe --level 3 --input "A,B,C"
```

## 测试说明

### 运行测试脚本

```bash
cd D:\wps-homework\KDevelop-Train\Coding\script
run_tests.bat
```

测试脚本会执行：
1. **单元测试**（saveapple_tests.exe）- 9个测试用例
2. **命令行测试**（TypingGameConsole.exe）- 模拟游戏运行

### 单元测试覆盖

- ✅ 初始状态验证
- ✅ Level 5 难度曲线
- ✅ Level 10 难度曲线
- ✅ 按键命中苹果
- ✅ 苹果掉落 miss
- ✅ 重复字母只命中一个
- ✅ 胜利时 isGameOver
- ✅ 失败时 isGameOver
- ✅ 胜利信号 accuracy 计算

## 游戏玩法

### 标准模式

1. 选择"开始游戏"进入标准模式
2. 选择关卡（Level 1-10）
3. 屏幕上会有苹果下落，每个苹果上有一个字母
4. 按下对应字母键消除苹果，获得分数
5. 达到目标分数即可通关进入下一关
6. 漏掉太多苹果（超过 Max Miss）会失败

### 自定义模式

1. 点击"设置"按钮
2. 选择"自定义模式"
3. 调整以下参数：
   - 初始速度
   - 最大苹果数
   - 目标分数
   - 最大失误数
4. 开始游戏

### 键盘控制

- **字母键（A-Z）**：消除对应字母的苹果
- **ESC 键**：暂停/继续游戏

### 难度曲线

| Level | 基础速度 | 生成间隔 | 最大苹果数 | 目标分数 | 最大失误 |
|-------|----------|----------|------------|----------|----------|
| 1 | 0.4 | 120 帧 | 2 | 10 | 10 |
| 2 | 0.56 | 111 帧 | 2 | 15 | 9 |
| 3 | 0.72 | 102 帧 | 3 | 20 | 8 |
| 4 | 0.88 | 93 帧 | 3 | 25 | 8 |
| 5 | 1.04 | 84 帧 | 4 | 30 | 7 |
| 6 | 1.2 | 75 帧 | 4 | 35 | 7 |
| 7 | 1.36 | 66 帧 | 5 | 40 | 6 |
| 8 | 1.52 | 57 帧 | 5 | 45 | 6 |
| 9 | 1.68 | 48 帧 | 6 | 50 | 5 |
| 10 | 1.84 | 40 帧 | 6 | 55 | 5 |

## 资源说明

### 图片资源

| 文件 | 用途 |
|------|------|
| `background.png` | 游戏主背景 |
| `apple.png` | 苹果图标（大） |
| `apple_s.png` | 苹果图标（小） |
| `saveapple.png` | 游戏标题 |
| `spaceshooter.png` | SpaceBattle 图标 |

### 音效资源

| 文件 | 触发时机 |
|------|----------|
| `hit.wav` | 成功消除苹果 |
| `miss.wav` | 苹果掉落未消除 |
| `success.wav` | 关卡通关成功 |
| `failure.wav` | 关卡通关失败 |
| `backgroundloop.wav` | 背景音乐 |

## 架构说明

### MVC 架构

- **Model** (`SaveAppleModel`) - 负责游戏核心逻辑、状态管理、难度计算
- **View** (`SaveAppleView`) - 负责游戏画面渲染、UI 显示
- **Controller** (`SaveAppleController`) - 负责协调 Model 和 View，处理用户输入

### 核心类

- `SaveAppleModel` - 游戏核心模型
- `SaveAppleView` - 游戏视图
- `SaveAppleController` - 游戏控制器
- `Apple` - 苹果数据结构
- `ResourceManager` - 资源管理器（单例模式）
- `LevelResultDialog` - 关卡结果对话框
- `SettingsDialog` - 设置对话框

## 常见问题

### Q: 运行时提示找不到 DLL？

A: 确保使用了 `build.bat` 脚本，它会自动使用 `windeployqt` 部署所有必需的 Qt DLL 和插件。

### Q: 背景图片或音效不显示？

A: 检查资源文件是否正确放置在 `Coding/res/` 目录下，并且 `TypingGame.qrc` 中的路径配置正确。

### Q: 单元测试失败？

A: 确保 Google Test 已通过 vcpkg 正确安装，并且在 CMake 配置时启用了测试。

### Q: 如何在 Qt Creator 中开发？

A: 打开 `Coding/CMakeLists.txt` 作为项目，配置 Qt 版本和构建套件即可。

## 开发规范

- 遵循 **Google C++ Style Guide**
- 成员变量使用 **尾部下划线命名**（如 `score_`）
- 使用 **Doxygen 注释**
- 使用 **Meyer 单例模式** + `std::unique_ptr` 防止内存泄漏
- 所有公共接口都应有对应测试

## 许可证

本项目仅供学习使用。

---

**祝游戏愉快！** 🍎
