# CardMatch 游戏构建指南

## 项目概述
基于 cocos2d-x 3.17 的纸牌消除类游戏，实现截图中的需求功能。

## 系统要求
- Windows 7/10/11
- Visual Studio 2015 或更高版本
- CMake 3.1+
- Python 2.7+（仅用于 cocos 工具链，非必需）

## 构建步骤

### 1. 使用 CMake 生成解决方案
```bash
cd C:\Users\lenovo\Desktop\cocos\CardMatch
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A Win32
```

### 2. 使用 Visual Studio 构建
- 打开 `build/CardMatch.sln`
- 选择 `Debug` 或 `Release` 配置
- 构建解决方案

### 3. 运行游戏
- 在 Visual Studio 中按 F5 运行
- 或直接运行 `build/bin/Debug/CardMatch.exe`

## 项目结构
```
CardMatch/
├── Classes/                 # C++ 源代码
│   ├── AppDelegate.h/cpp    # 应用入口
│   ├── CardData.h/cpp       # 数据层（M）
│   ├── CardLogic.h/cpp      # 逻辑层（C）
│   ├── CardView.h/cpp       # 视图层（V）
│   └── GameScene.h/cpp      # 主场景
├── Resources/              # 游戏资源
│   └── res/                # 卡牌图片素材
├── proj.win32/             # Windows 平台文件
├── CMakeLists.txt          # CMake 构建配置
└── BUILD.md                # 本文件
```

## 已实现功能

### 核心需求
1. ✅ **手牌区翻牌替换**
   - 点击手牌区 `A♥`，`A♥` 会平移到手牌区的顶部牌（`4♣`）并替换它
   - 使用 `MoveTo` 动画

2. ✅ **桌面牌和手牌区顶部牌匹配**
   - 点击桌面牌的 `3♦`，卡牌会和手牌区顶部的 `4♣` 进行匹配
   - 匹配规则：点数相差 ±1，无花色限制
   - `3♦` 平移到手牌区顶部牌位置并替换

3. ✅ **回退功能**
   - 点击回退按钮，卡牌反着平移到原位置
   - 支持连续多次回退
   - 使用操作历史栈实现

### 技术实现
- **MVC 架构**：严格分离数据、逻辑、视图
- **动画系统**：`MoveTo` 平移动画、翻转动画
- **事件系统**：触摸事件、按钮事件
- **资源管理**：自动加载卡牌图片资源

## 扩展性设计

### 添加新卡牌
1. 在 `CardData.h` 中添加卡牌数据
2. 在 `CardView.cpp` 中更新图片路径逻辑
3. 在 `GameScene.cpp` 中创建卡牌视图

### 添加新回退类型
1. 在 `CardData.h` 的 `OperationType` 中添加新类型
2. 在 `CardLogic.cpp` 中实现 `undoXxx()` 方法
3. 在 `GameScene.cpp` 中实现对应的动画

## 已知问题
1. 部分卡牌图片路径可能需要调整
2. 回退动画需要进一步优化
3. 游戏逻辑需要更多测试用例

## 调试信息
游戏运行时按 FPS 显示帧率，控制台输出游戏状态信息。