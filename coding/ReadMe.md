# TypingGame - 拯救苹果打字练习游戏

![游戏封面](res/photo/saveapple.png)

---

## 目录

- [项目简介](#项目简介)
  - [核心特性](#核心特性)
  - [技术栈](#技术栈)
- [项目结构](#项目结构)
  - [目录布局](#目录布局)
  - [核心文件说明](#核心文件说明)
- [依赖环境](#依赖环境)
  - [必需软件](#必需软件)
  - [环境变量配置](#环境变量配置)
- [构建说明](#构建说明)
  - [使用构建脚本](#使用构建脚本)
  - [手动构建步骤](#手动构建步骤)
  - [构建输出说明](#构建输出说明)
- [运行说明](#运行说明)
  - [运行主游戏](#运行主游戏)
  - [命令行测试模式](#命令行测试模式)
  - [单元测试](#单元测试)
- [游戏玩法](#游戏玩法)
  - [标准模式](#标准模式)
  - [自定义模式](#自定义模式)
  - [键盘控制](#键盘控制)
  - [难度曲线详解](#难度曲线详解)
- [技术架构](#技术架构)
  - [MVC 架构设计](#mvc-架构设计)
  - [核心类说明](#核心类说明)
  - [游戏循环机制](#游戏循环机制)
  - [资源管理系统](#资源管理系统)
- [核心实现细节](#核心实现细节)
  - [苹果生成与移动](#苹果生成与移动)
  - [按键击中逻辑](#按键击中逻辑)
  - [胜负判定机制](#胜负判定机制)
  - [九宫格背景缩放](#九宫格背景缩放)
- [测试体系](#测试体系)
  - [单元测试覆盖](#单元测试覆盖)
  - [命令行测试](#命令行测试)
- [开发规范](#开发规范)
  - [代码风格](#代码风格)
  - [命名约定](#命名约定)
  - [设计模式](#设计模式)
- [常见问题](#常见问题)
- [许可证](#许可证)

---

## 项目简介

TypingGame 是一个基于 **Qt 5.x** 框架开发的打字练习游戏，采用经典的 MVC（Model-View-Controller）架构设计。游戏核心玩法是玩家在苹果从屏幕顶部掉落时，按下对应字母键来消除苹果，从而练习打字速度和准确性。

### 核心特性

| 特性 | 说明 |
|------|------|
| **标准模式** | 10 个关卡，难度递进设计，适合循序渐进练习 |
| **自定义模式** | 完全自定义游戏参数：速度、苹果数、目标分数、失误上限 |
| **实时音效反馈** | 击中、失误、通关等多种音效，增强游戏体验 |
| **响应式设计** | 支持窗口缩放，背景自适应不失真 |
| **完整测试体系** | 单元测试 + 命令行测试，保证代码质量 |
| **精美 UI** | 紫色渐变主题，九宫格背景，手绘苹果渲染 |

### 技术栈

| 分类 | 技术 | 版本要求 |
|------|------|----------|
| 框架 | Qt | 5.15+ |
| 编译器 | MSVC | 2022 |
| 构建工具 | CMake | 3.15+ |
| 包管理 | vcpkg | 最新 |
| 测试框架 | Google Test | 最新 |
| 语言 | C++ | C++17 |

---

## 项目结构

### 目录布局

```
KDevelop-Train/
├── Coding/                              # 主代码目录
│   ├── res/                             # 资源文件
│   │   ├── photo/                       # 图片资源
│   │   │   ├── apple.png                # 苹果图标（大）
│   │   │   ├── apple_s.png              # 苹果图标（小）
│   │   │   ├── background.png           # 游戏背景图
│   │   │   ├── background1.png          # 备用背景
│   │   │   ├── saveapple.png            # 游戏标题图
│   │   │   ├── space.png                # 太空大战背景
│   │   │   ├── space1.png               # 太空大战备用背景
│   │   │   └── spaceshooter.png         # 太空大战图标
│   │   └── sounds/                      # 音效资源
│   │       ├── backgroundloop.wav       # 背景音乐
│   │       ├── hit.wav                  # 击中音效
│   │       ├── miss.wav                 # 失误音效
│   │       ├── success.wav              # 成功音效
│   │       └── failure.wav              # 失败音效
│   ├── script/                          # 脚本与文档
│   │   ├── build1.bat                   # 构建脚本
│   │   ├── run_tests.bat                # 测试脚本
│   │   ├── 操作手册.docx                # 操作手册
│   │   ├── 西北大学_刘守炜_拯救苹果项目.docx   # 项目文档
│   │   └── 质量检查.docx                # 质量检查文档
│   ├── src/                             # C++ 源代码
│   │   ├── Common/                      # 公共组件
│   │   │   ├── GameBaseWidget.cpp/h     # 游戏窗口抽象基类
│   │   │   └── ResourceManager.cpp/h    # 资源管理器（单例）
│   │   ├── Games/                       # 游戏模块
│   │   │   ├── SaveApple/               # 拯救苹果游戏
│   │   │   │   ├── Controller/          # 控制器层
│   │   │   │   │   └── SaveAppleController.cpp/h
│   │   │   │   ├── Model/               # 模型层
│   │   │   │   │   ├── Apple.h          # 苹果数据结构
│   │   │   │   │   └── SaveAppleModel.cpp/h
│   │   │   │   ├── View/                # 视图层
│   │   │   │   │   └── SaveAppleView.cpp/h
│   │   │   │   ├── LevelResultDialog.cpp/h   # 结算对话框
│   │   │   │   └── SettingsDialog.cpp/h      # 设置对话框
│   │   │   └── SpaceTypingDefender/     # 太空大战游戏
│   │   │       ├── Controller/          # 控制器层
│   │   │       │   └── SpaceController.cpp/h
│   │   │       ├── Model/               # 模型层
│   │   │       │   ├── SpaceModel.cpp/h
│   │   │       │   ├── AiWordProvider.cpp/h
│   │   │       │   ├── Enemy.h
│   │   │       │   ├── Bullet.h
│   │   │       │   ├── BonusWord.h
│   │   │       │   └── GameState.h
│   │   │       ├── View/                # 视图层
│   │   │       │   └── SpaceView.cpp/h
│   │   │       └── SpaceSettingsDialog.cpp/h
│   │   ├── tests/                       # 单元测试
│   │   │   ├── CMakeLists.txt
│   │   │   └── test_save_apple_model.cpp
│   │   ├── main.cpp                     # 主程序入口
│   │   ├── console_test_main.cpp        # 命令行测试入口
│   │   ├── TypingGame.cpp/h             # 主窗口类
│   │   ├── TypingGame.qrc               # Qt 资源文件
│   │   ├── qt.cmake                     # Qt 配置模块
│   │   └── CMakeLists.txt               # 子项目 CMake
│   ├── CMakeLists.txt                   # 根项目 CMake
│   ├── .gitignore                       # Git 忽略配置
│   └── ReadMe.md                        # 项目说明文档
├── build/                               # 构建输出目录（自动生成）
│   ├── src/
│   │   ├── Debug/
│   │   └── Release/
│   └── src/tests/
│       ├── Debug/
│       └── Release/
└── temp_clean_repo/                     # 备份目录
```

### 核心文件说明

| 文件 | 路径 | 功能说明 |
|------|------|----------|
| `main.cpp` | `src/main.cpp` | 程序入口，创建主窗口 |
| `TypingGame.cpp/h` | `src/TypingGame.cpp/h` | 主窗口类，管理游戏切换 |
| `GameBaseWidget.cpp/h` | `src/Common/GameBaseWidget.cpp/h` | 游戏窗口抽象基类 |
| `ResourceManager.cpp/h` | `src/Common/ResourceManager.cpp/h` | 资源管理器单例 |
| `SaveAppleModel.cpp/h` | `src/Games/SaveApple/Model/SaveAppleModel.cpp/h` | 拯救苹果游戏逻辑 |
| `SaveAppleView.cpp/h` | `src/Games/SaveApple/View/SaveAppleView.cpp/h` | 拯救苹果视图渲染 |
| `SaveAppleController.cpp/h` | `src/Games/SaveApple/Controller/SaveAppleController.cpp/h` | 拯救苹果控制器 |
| `SettingsDialog.cpp/h` | `src/Games/SaveApple/SettingsDialog.cpp/h` | 设置对话框 |
| `LevelResultDialog.cpp/h` | `src/Games/SaveApple/LevelResultDialog.cpp/h` | 结算对话框 |
| `SpaceModel.cpp/h` | `src/Games/SpaceTypingDefender/Model/SpaceModel.cpp/h` | 太空大战游戏逻辑 |
| `console_test_main.cpp` | `src/console_test_main.cpp` | 命令行测试入口 |
| `test_save_apple_model.cpp` | `src/tests/test_save_apple_model.cpp` | 单元测试用例 |

---

## 依赖环境

### 必需软件

1. **Qt 5.x** - 图形界面框架
   - 通过 vcpkg 安装：`vcpkg install qt5:x64-windows`
   - 或从 [Qt 官网](https://www.qt.io/) 下载离线安装包

2. **vcpkg** - C++ 包管理器
   - 安装路径：`D:\thirdparty_install\vcpkg`
   - 用于管理 Qt、Google Test 等依赖

3. **Visual Studio 2022** - C++ 编译器
   - 安装工作负载：Desktop development with C++
   - 包含 MSVC 19.40+ 编译器

4. **CMake** - 跨平台构建工具
   - 版本要求：3.15 或以上
   - 添加到系统 PATH

5. **Google Test** - 单元测试框架（可选）
   - 通过 vcpkg 安装：`vcpkg install gtest:x64-windows`

### 环境变量配置

```powershell
# 设置 vcpkg 路径
$env:VCPKG_ROOT = "D:\thirdparty_install\vcpkg"
$env:PATH = "$env:VCPKG_ROOT\installed\x64-windows\bin;$env:PATH"

# 设置 Qt 路径（如果通过官网安装）
# $env:QTDIR = "C:\Qt\5.15.2\msvc2019_64"
# $env:PATH = "$env:QTDIR\bin;$env:PATH"
```

---

## 构建说明

### 使用构建脚本（推荐）

构建脚本 `build1.bat` 会自动完成所有构建步骤：

```powershell
# 进入脚本目录
cd D:\wps-homework\KDevelop-Train\Coding\script

# 运行构建脚本
.\build1.bat
```

**构建脚本执行步骤**：

| 步骤 | 操作 | 说明 |
|------|------|------|
| [1/8] | 配置 CMake | 指定 VS2022 + x64 + vcpkg 路径 |
| [2/8] | 编译 Release | MSBuild 编译项目 |
| [3/8] | windeployqt | 部署 Qt 依赖 DLL |
| [4/8] | 复制平台插件 | 复制 qwindows.dll |
| [5/8] | 复制音频插件 | 复制 mediaservice/audio |
| [6/8] | 复制运行时依赖 | pcre、png、icu、VC++ 等 |
| [7/8] | 复制额外 Qt 库 | freetype、harfbuzz、jpeg 等 |
| [8/8] | 完成 | 提示构建结果 |

### 手动构建步骤

如果需要自定义构建配置，可按以下步骤操作：

```powershell
# 1. 创建构建目录
cd D:\wps-homework\KDevelop-Train
mkdir build -Force
cd build

# 2. 配置 CMake
cmake ..\Coding -G "Visual Studio 17 2022" -A x64 ^
    -DCMAKE_PREFIX_PATH="D:\thirdparty_install\vcpkg\installed\x64-windows" ^
    -DCMAKE_TOOLCHAIN_FILE="D:\thirdparty_install\vcpkg\scripts\buildsystems\vcpkg.cmake" ^
    -DBUILD_TESTING=ON

# 3. 编译项目
cmake --build . --config Release --parallel 8

# 4. 部署 Qt 依赖
cd src\Release
"D:\thirdparty_install\vcpkg\installed\x64-windows\tools\qt5\bin\windeployqt.exe" ^
    --no-translations ^
    --no-compiler-runtime ^
    TypingGame.exe

# 5. 复制平台插件
mkdir platforms -Force
xcopy /Y "D:\thirdparty_install\vcpkg\installed\x64-windows\plugins\platforms\qwindows.dll" platforms\
```

### 构建输出说明

构建完成后，输出文件位于 `D:\wps-homework\KDevelop-Train\build\src\Release\`：

| 文件 | 说明 |
|------|------|
| `TypingGame.exe` | 主游戏可执行文件 |
| `TypingGameConsole.exe` | 命令行测试可执行文件 |
| `Qt5Core.dll` | Qt 核心库 |
| `Qt5Gui.dll` | Qt GUI 库 |
| `Qt5Widgets.dll` | Qt 控件库 |
| `Qt5Multimedia.dll` | Qt 多媒体库 |
| `platforms/qwindows.dll` | Windows 平台插件 |
| `mediaservice/` | 音频服务插件 |
| `audio/` | 音频后端插件 |

---

## 运行说明

### 运行主游戏

```powershell
# 直接运行
D:\wps-homework\KDevelop-Train\build\src\Release\TypingGame.exe

# 或通过 PowerShell 设置路径后运行
$env:PATH = "D:\thirdparty_install\vcpkg\installed\x64-windows\bin;" + $env:PATH
& "D:\wps-homework\KDevelop-Train\build\src\Release\TypingGame.exe"
```

### 命令行测试模式

命令行测试允许模拟游戏运行，用于自动化测试和调试：

```powershell
# 基本用法
TypingGameConsole.exe --level <关卡> --input <按键序列>

# 示例：Level 3，依次输入 A、B、C
TypingGameConsole.exe --level 3 --input "A,B,C"

# 完整参数说明
TypingGameConsole.exe --help
```

**命令行参数**：

| 参数 | 说明 | 默认值 |
|------|------|--------|
| `--level` | 指定游戏关卡（1-10） | 1 |
| `--input` | 模拟按键输入，逗号分隔 | 空 |
| `--mode` | 游戏模式（standard/custom） | standard |
| `--speed` | 自定义速度（仅 custom 模式） | 0.4 |
| `--max-apples` | 最大苹果数（仅 custom 模式） | 5 |
| `--target-score` | 目标分数（仅 custom 模式） | 10 |
| `--max-miss` | 最大失误数（仅 custom 模式） | 10 |

### 单元测试

运行单元测试验证游戏逻辑正确性：

```powershell
# 进入测试目录
cd D:\wps-homework\KDevelop-Train\build\src\tests\Release

# 运行测试
.\saveapple_tests.exe

# 或使用测试脚本
cd D:\wps-homework\KDevelop-Train\Coding\script
.\run_tests.bat
```

---

## 游戏玩法

### 标准模式

1. 点击主界面的"开始游戏"按钮
2. 选择关卡（Level 1-10）
3. 苹果从屏幕顶部随机位置掉落，每个苹果上显示一个字母
4. 按下对应字母键消除苹果，获得 1 分
5. 达到目标分数即可通关进入下一关
6. 漏掉太多苹果（超过 Max Miss）会导致游戏失败

### 自定义模式

1. 点击主界面的"设置"按钮
2. 在设置对话框中选择"自定义模式"
3. 调整以下参数：
   - **初始速度**：苹果下落的初始速度（0.1-1.0）
   - **最大苹果数**：屏幕上同时存在的最大苹果数量（1-10）
   - **目标分数**：通关所需的分数（5-100）
   - **最大失误数**：允许漏掉的苹果数量（1-20）
4. 点击"确定"保存设置
5. 点击"开始游戏"进入自定义游戏

### 键盘控制

| 按键 | 功能 |
|------|------|
| **A-Z** | 消除对应字母的苹果 |
| **ESC** | 暂停/继续游戏 |
| **Space** | 快速暂停（仅在暂停界面） |

### 难度曲线详解

标准模式下，每个关卡的难度参数如下：

| Level | 基础速度 | 生成间隔 | 最大苹果数 | 目标分数 | 最大失误 |
|-------|----------|----------|------------|----------|----------|
| 1 | 0.40 | 120 帧 | 2 | 10 | 12 |
| 2 | 0.48 | 113 帧 | 2 | 15 | 11 |
| 3 | 0.56 | 106 帧 | 3 | 20 | 11 |
| 4 | 0.64 | 99 帧 | 3 | 25 | 10 |
| 5 | 0.72 | 92 帧 | 4 | 30 | 10 |
| 6 | 0.80 | 85 帧 | 4 | 35 | 9 |
| 7 | 0.88 | 78 帧 | 5 | 40 | 9 |
| 8 | 0.96 | 71 帧 | 5 | 45 | 8 |
| 9 | 1.04 | 64 帧 | 5 | 50 | 8 |
| 10 | 1.12 | 57 帧 | 5 | 55 | 7 |

**难度计算公式**：

```cpp
base_speed_ = 0.40 + (level_ - 1) * 0.08;
generate_interval_ = std::max(50, 120 - (level_ - 1) * 7);
max_apple_count_ = std::min(5, 2 + (level_ - 1) / 2);
target_score_ = 10 + (level_ - 1) * 5;
max_miss_ = std::max(6, static_cast<int>(12 - (level_ - 1) * 0.6));
```

---

## 技术架构

### MVC 架构设计

项目采用经典的 MVC 分层架构，职责清晰分离：

```
┌─────────────────────────────────────────────────────────┐
│                      View (视图层)                       │
│  ┌─────────────────────────────────────────────────┐    │
│  │  SaveAppleView / SpaceView                      │    │
│  │  - 绘制背景、苹果、UI元素                        │    │
│  │  - 捕获键盘事件                                 │    │
│  │  - 响应窗口大小变化                             │    │
│  └─────────────────────────────────────────────────┘    │
└───────────────────────────┬─────────────────────────────┘
                            │ 信号/槽
                            ▼
┌─────────────────────────────────────────────────────────┐
│                   Controller (控制层)                    │
│  ┌─────────────────────────────────────────────────┐    │
│  │  SaveAppleController / SpaceController          │    │
│  │  - 驱动游戏循环（定时器）                        │    │
│  │  - 处理用户输入                                 │    │
│  │  - 协调 Model 与 View                          │    │
│  └─────────────────────────────────────────────────┘    │
└───────────────────────────┬─────────────────────────────┘
                            │ 调用
                            ▼
┌─────────────────────────────────────────────────────────┐
│                      Model (模型层)                      │
│  ┌─────────────────────────────────────────────────┐    │
│  │  SaveAppleModel / SpaceModel                    │    │
│  │  - 游戏状态管理                                 │    │
│  │  - 核心逻辑计算                                 │    │
│  │  - 胜负判定                                     │    │
│  └─────────────────────────────────────────────────┘    │
└─────────────────────────────────────────────────────────┘
```

### 核心类说明

| 类名 | 职责 | 关键方法 |
|------|------|----------|
| `GameBaseWidget` | 游戏窗口抽象基类 | `startGame()`, `pauseGame()`, `stopGame()` |
| `ResourceManager` | 资源管理器单例 | `instance()`, `backgroundPixmap()`, `playHitSound()` |
| `SaveAppleModel` | 拯救苹果游戏逻辑 | `startNewGame()`, `updateFrame()`, `handleKeyPress()` |
| `SaveAppleView` | 拯救苹果视图渲染 | `paintEvent()`, `resizeEvent()`, `drawBackground()` |
| `SaveAppleController` | 拯救苹果控制器 | `onGameLoop()`, `handleKeyPress()` |
| `SettingsDialog` | 设置对话框 | `accept()`, `updateSpeedLabel()` |
| `LevelResultDialog` | 结算对话框 | `setResult()`, `onContinueClicked()` |

### 游戏循环机制

游戏循环采用 **DeltaTime 时间补偿**机制，确保游戏速度与帧率无关：

```cpp
// SaveAppleController::onGameLoop()
void SaveAppleController::onGameLoop() {
    qreal deltaTime = frame_timer_.elapsed() / 1000.0;  // 转换为秒
    frame_timer_.restart();
    deltaTime = std::min(deltaTime, 0.1);  // 钳位防止跳帧
    
    model_->updateFrame(deltaTime, bottomLine_, radius_, view_->width());
    view_->update();
}
```

**位移计算公式**：
```cpp
// SaveAppleModel::updateFrame()
apple.position.ry() += apple.speed * 70.0 * deltaTime;
```

其中 `70.0` 是速度缩放因子，将抽象速度值转换为像素/秒。

### 资源管理系统

`ResourceManager` 采用 **Meyer's Singleton** 模式实现线程安全的单例：

```cpp
// ResourceManager::instance()
ResourceManager& ResourceManager::instance() {
    static ResourceManager instance;  // 局部静态变量，线程安全初始化
    return instance;
}
```

**资源加载策略**：
- 背景图：首次访问时加载，静态缓存
- 音效：使用 `std::unique_ptr<QSoundEffect>` 延迟加载
- 样式模板：预定义 QSS 字符串，运行时替换占位符

---

## 核心实现细节

### 苹果生成与移动

**生成逻辑**（`SaveAppleModel::generateApple()`）：

```cpp
void SaveAppleModel::generateApple(int width, qreal radius) {
    // 检查最大苹果数限制
    if (apples_.size() >= max_apple_count_) return;
    
    // 收集可用字母（排除已活跃的字母）
    QList<QChar> available;
    for (char c = 'A'; c <= 'Z'; ++c) {
        if (!active_letters_.contains(c))
            available.append(c);
    }
    if (available.isEmpty()) return;
    
    // 随机选择字母
    QChar letter = available[QRandomGenerator::global()->bounded(available.size())];
    
    // 创建苹果
    Apple apple;
    apple.letter = letter;
    apple.speed = base_speed_;
    apple.is_active = true;
    apple.position = QPointF(
        radius + QRandomGenerator::global()->bounded(width - 2 * radius),
        -radius
    );
    
    apples_.append(apple);
    active_letters_.insert(letter);
}
```

**移动逻辑**（`SaveAppleModel::updateFrame()`）：

```cpp
void SaveAppleModel::updateFrame(qreal deltaTime, qreal bottomLine, qreal radius, int width) {
    frame_counter_++;
    
    // 按间隔生成新苹果
    if (frame_counter_ % generate_interval_ == 0) {
        generateApple(width, radius);
    }
    
    // 更新苹果位置
    for (auto& apple : apples_) {
        if (apple.is_active) {
            apple.position.ry() += apple.speed * 70.0 * deltaTime;
        }
    }
    
    // 检查边界
    checkBoundaryAndRemove(bottomLine);
    
    // 胜负判定
    checkGameOver();
}
```

### 按键击中逻辑

**击中检测**（`SaveAppleModel::handleKeyPress()`）：

```cpp
void SaveAppleModel::handleKeyPress(QChar letter) {
    // 快速检查字母是否活跃
    if (!active_letters_.contains(letter))
        return;
    
    // 逆序遍历，优先击中最新生成的苹果
    for (int i = static_cast<int>(apples_.size()) - 1; i >= 0; --i) {
        if (apples_[i].is_active && apples_[i].letter == letter) {
            score_++;
            active_letters_.remove(letter);
            apples_.removeAt(i);
            emit appleHit();  // 发送击中信号
            emit dataChanged();
            return;
        }
    }
}
```

### 胜负判定机制

**判定逻辑**（`SaveAppleModel::updateFrame()`）：

```cpp
void SaveAppleModel::checkGameOver() {
    // 计算准确率
    int totalAttempts = score_ + miss_;
    int accuracy = totalAttempts > 0 ? (score_ * 100) / totalAttempts : 0;
    
    // 胜利条件：达到目标分数
    if (score_ >= target_score_) {
        emit gameFinished(true, level_, accuracy);
        return;
    }
    
    // 失败条件：超过最大失误数
    if (miss_ >= max_miss_) {
        emit gameFinished(false, level_, accuracy);
    }
}
```

### 九宫格背景缩放

**设计目的**：避免背景图片拉伸时四角变形。

**实现原理**（`SaveAppleView::drawBackground()`）：

```cpp
void SaveAppleView::drawBackground(QPainter& painter) {
    QPixmap bgPixmap = ResourceManager::instance().backgroundPixmap();
    if (bgPixmap.isNull()) return;
    
    // 定义不拉伸区域（像素）
    const int left = 1064, top = 577, right = 10, bottom = 469;
    int srcW = bgPixmap.width();
    int srcH = bgPixmap.height();
    
    // 检查边界有效性
    if (left + right > srcW || top + bottom > srcH) {
        painter.drawPixmap(rect(), bgPixmap);
        return;
    }
    
    // 计算 3x3 网格的源矩形和目标矩形
    QRect srcRects[3][3];
    QRect dstRects[3][3];
    
    // 填充源矩形
    srcRects[0][0] = QRect(0, 0, left, top);
    srcRects[0][1] = QRect(left, 0, srcW - left - right, top);
    srcRects[0][2] = QRect(srcW - right, 0, right, top);
    // ... 中间行和底行类似
    
    // 填充目标矩形
    dstRects[0][0] = QRect(0, 0, left, top);
    dstRects[0][1] = QRect(left, 0, width() - left - right, top);
    dstRects[0][2] = QRect(width() - right, 0, right, top);
    // ... 中间行和底行类似
    
    // 绘制 3x3 网格
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            painter.drawPixmap(dstRects[i][j], bgPixmap, srcRects[i][j]);
}
```

---

## 测试体系

### 单元测试覆盖

单元测试基于 **Google Test** 框架，覆盖以下场景：

| 测试用例 | 验证内容 | 期望结果 |
|----------|----------|----------|
| `testInitialState` | 初始状态验证 | score=0, miss=0, level=1 |
| `testLevel5Difficulty` | Level 5 难度曲线 | speed=0.72, interval=92 |
| `testLevel10Difficulty` | Level 10 难度曲线 | speed=1.12, interval=57 |
| `testKeyHitApple` | 按键命中苹果 | score+1, apple removed |
| `testAppleMiss` | 苹果掉落 miss | miss+1, apple removed |
| `testDuplicateLetter` | 重复字母只命中一个 | 只移除一个苹果 |
| `testWinCondition` | 胜利判定 | isGameOver=true, signal emitted |
| `testLoseCondition` | 失败判定 | isGameOver=true, signal emitted |
| `testAccuracyCalculation` | 准确率计算 | 正确计算百分比 |

### 命令行测试

命令行测试允许通过参数模拟游戏运行：

```cpp
// console_test_main.cpp
int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    
    QCommandLineParser parser;
    parser.addOption({{"l", "level"}, "关卡", "level", "1"});
    parser.addOption({{"i", "input"}, "按键输入", "input", ""});
    parser.process(app);
    
    SaveAppleModel model;
    model.setLevel(parser.value("level").toInt());
    
    // 模拟按键输入
    QStringList inputs = parser.value("input").split(',');
    for (const QString& input : inputs) {
        model.handleKeyPress(input.at(0).toUpper());
    }
    
    return 0;
}
```

---

## 开发规范

### 代码风格

- 遵循 **Google C++ Style Guide**
- 使用 **Doxygen 风格注释**
- 每行代码不超过 120 字符
- 函数体不超过 50 行

### 命名约定

| 类型 | 命名规则 | 示例 |
|------|----------|------|
| 类名 | PascalCase | `SaveAppleModel` |
| 成员变量 | snake_case + 尾部下划线 | `score_`, `base_speed_` |
| 局部变量 | snake_case | `delta_time`, `apple_count` |
| 函数名 | camelCase | `updateFrame`, `handleKeyPress` |
| 宏/常量 | UPPER_SNAKE_CASE | `MAX_LEVEL`, `DEFAULT_SPEED` |

### 设计模式

| 模式 | 应用场景 | 实现方式 |
|------|----------|----------|
| **Singleton** | 资源管理器 | Meyer's Singleton |
| **MVC** | 游戏架构 | 三层分离 |
| **Observer** | 信号槽机制 | Qt Signal/Slot |
| **Factory** | 游戏创建 | 主窗口创建子游戏 |

---

## 资源说明

### 图片资源

| 文件 | 用途 | 所属游戏 |
|------|------|----------|
| `background.png` | 拯救苹果游戏背景 | 拯救苹果 |
| `background1.png` | 拯救苹果备用背景 | 拯救苹果 |
| `apple.png` | 苹果图标（大） | 拯救苹果 |
| `apple_s.png` | 苹果图标（小） | 拯救苹果 |
| `saveapple.png` | 拯救苹果游戏标题 | 拯救苹果 |
| `space.png` | 太空大战游戏背景 | 太空大战 |
| `space1.png` | 太空大战备用背景 | 太空大战 |
| `spaceshooter.png` | 太空大战图标 | 太空大战 |

### 音效资源

| 文件 | 触发时机 | 所属游戏 |
|------|----------|----------|
| `hit.wav` | 成功消除/击中 | 通用 |
| `miss.wav` | 苹果掉落/失误 | 拯救苹果 |
| `success.wav` | 关卡通关成功 | 通用 |
| `failure.wav` | 关卡通关失败 | 通用 |
| `backgroundloop.wav` | 背景音乐 | 通用 |

---

## 常见问题

### Q: 运行时提示找不到 DLL？

**A**: 确保使用了 `build1.bat` 脚本，它会自动使用 `windeployqt` 部署所有必需的 Qt DLL 和插件。如果手动构建，请确保 Qt 安装目录的 `bin` 文件夹在系统 PATH 中。

### Q: 背景图片或音效不显示？

**A**: 检查资源文件是否正确放置在 `Coding/res/` 目录下，并且 `TypingGame.qrc` 中的路径配置正确。可以使用 Qt Creator 打开 `.qrc` 文件验证资源是否正确加载。

### Q: 单元测试失败？

**A**: 确保 Google Test 已通过 vcpkg 正确安装：
```powershell
vcpkg install gtest:x64-windows
```
并在 CMake 配置时启用了测试：
```powershell
cmake -DBUILD_TESTING=ON ...
```

### Q: 如何在 Qt Creator 中开发？

**A**: 
1. 打开 Qt Creator
2. 选择 "Open Project"
3. 选择 `Coding/CMakeLists.txt`
4. 配置构建套件（确保选择 MSVC 2022 x64）
5. 点击 "Configure" 完成项目加载

### Q: 游戏运行卡顿？

**A**: 
1. 确保使用 Release 版本运行
2. 检查是否启用了垂直同步
3. 关闭其他占用大量资源的程序

### Q: 太空大战的 AI 单词生成不工作？

**A**: AI 单词生成需要网络连接和腾讯混元 API 密钥。如果网络不可用，游戏会自动使用离线水果单词列表作为后备。

---

## 许可证

本项目仅供学习使用，禁止用于商业用途。

---

**祝游戏愉快！** 🍎🚀

---

*项目维护：西北大学 刘守炜*
