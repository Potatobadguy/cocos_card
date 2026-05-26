# CardMatch 游戏设计文档

## 项目背景
基于 cocos2d-x 3.17 的纸牌消除类游戏开发，实现截图中的需求功能。

## 需求分析

### 原始需求（截图提取）
1. **手牌区翻牌替换**
   - 点击手牌区 `A♥`，`A♥` 会平移到手牌区的顶部牌（`4♣`）并替换它作为新的顶部牌

2. **桌面牌和手牌区顶部牌匹配**
   - 点击桌面牌的 `3♦`，卡牌会和手牌区顶部的 `4♣` 进行匹配
   - 匹配规则：桌面牌区的牌只要和手牌区顶部牌点数差1就可以匹配，无花色要求
   - 点击的桌面牌（`3♦`）会平移到手牌区的顶部牌（`4♣`）并替换它作为新的手牌区的顶部牌

3. **回退功能**
   - 场景：点击 `3♦` -> 点击 `A♥` -> 点击 `2♣` 后
   - 连续多次点击 **回退按钮**，各卡牌需要反着平移到原位置
   - 直到无回退记录可回退

## 技术架构

### MVC 分层架构
```
┌─────────────────────────────────────────┐
│              View Layer                 │
│  (CardView, GameScene)                  │
│  - 卡牌渲染、动画、UI交互                │
└─────────────────────────────────────────┘
                    │
┌─────────────────────────────────────────┐
│            Controller Layer             │
│  (CardLogic)                            │
│  - 游戏规则、匹配逻辑、回退系统          │
└─────────────────────────────────────────┘
                    │
┌─────────────────────────────────────────┐
│             Model Layer                 │
│  (CardData, GameState)                  │
│  - 卡牌数据、游戏状态、操作历史          │
└─────────────────────────────────────────┘
```

### 类设计

#### 1. 数据层（Model）
- **Card**：卡牌数据模型（ID、花色、点数、状态、位置）
- **GameState**：游戏状态管理（卡牌集合、区域管理、操作历史）
- **OperationRecord**：操作记录（类型、卡牌ID、位置信息）

#### 2. 逻辑层（Controller）
- **CardLogic**：游戏逻辑控制器
  - 匹配规则验证（点数差 ±1）
  - 操作执行（抽牌、匹配、交换）
  - 回退系统（操作历史栈）

#### 3. 视图层（View）
- **CardView**：卡牌精灵
  - 卡牌渲染（牌背、牌面、数字、花色）
  - 动画系统（翻转、移动、匹配动画）
- **GameScene**：主游戏场景
  - 区域布局（主牌区 1080×1500，堆牌区 1080×580）
  - 事件处理（点击、按钮）
  - 游戏流程控制

## 核心算法

### 匹配算法
```cpp
bool Card::canMatchWith(const Card& other) const {
    // 匹配规则：点数相差1（±1）
    int diff = abs((int)_rank - (int)other._rank);
    return (diff == 1);
}
```

### 回退系统
```cpp
// 操作历史栈
std::stack<OperationRecord> _operationHistory;

// 记录操作
void recordOperation(OperationType type, int cardId1, int cardId2, int oldPos, int newPos);

// 执行回退
OperationRecord undo() {
    if (_operationHistory.empty()) return;
    OperationRecord record = _operationHistory.top();
    _operationHistory.pop();
    
    // 根据操作类型执行不同的回退逻辑
    switch (record.type) {
        case OP_DRAW: undoDraw(record); break;
        case OP_MATCH: undoMatch(record); break;
        case OP_SWAP_HAND: undoSwap(record); break;
    }
}
```

## 动画系统

### 平移动画（MoveTo）
```cpp
void CardView::moveToPosition(const Vec2& targetPos, function<void()> callback) {
    auto moveAction = MoveTo::create(0.3f, targetPos);
    if (callback) {
        this->runAction(Sequence::create(moveAction, CallFunc::create(callback), nullptr));
    } else {
        this->runAction(moveAction);
    }
}
```

### 翻转动画
```cpp
void CardView::flipCard(function<void()> callback) {
    auto flipAction = Sequence::create(
        ScaleTo::create(0.15f, 0.0f, 1.0f),
        CallFunc::create([this]() { this->setFaceUp(!_faceUp); }),
        ScaleTo::create(0.15f, 1.0f, 1.0f),
        nullptr
    );
    this->runAction(flipAction);
}
```

## 扩展性设计

### 1. 添加新卡牌类型
```cpp
// 步骤1：在 CardData.h 中扩展枚举
enum CardType {
    TYPE_STANDARD,      // 标准卡牌
    TYPE_WILD,          // 万能牌
    TYPE_BONUS          // 奖励牌
};

// 步骤2：在 Card 类中添加类型字段
class Card {
    CardType _type;
    // ...
};

// 步骤3：在 CardLogic 中添加特殊规则
bool CardLogic::canMatchCard(int deckCardId) const {
    const Card* deckCard = _gameState->getCard(deckCardId);
    if (deckCard->getType() == TYPE_WILD) {
        return true; // 万能牌可以匹配任何牌
    }
    // ... 原有匹配逻辑
}
```

### 2. 添加新回退类型
```cpp
// 步骤1：在 OperationType 中添加新类型
enum OperationType {
    OP_DRAW,
    OP_MATCH,
    OP_SWAP_HAND,
    OP_SPECIAL_EFFECT  // 新增特殊效果回退
};

// 步骤2：在 CardLogic 中实现回退逻辑
bool CardLogic::undoSpecialEffect(const OperationRecord& record) {
    // 实现特殊效果的回退逻辑
    return true;
}

// 步骤3：在 GameScene 中实现对应的动画
void GameScene::onSpecialEffectComplete(int cardId) {
    // 特殊效果动画完成后的处理
}
```

### 3. 添加新游戏模式
```cpp
// 步骤1：创建新的 GameMode 类
class TimeAttackMode : public GameMode {
    // 实现时间攻击模式的特殊规则
};

// 步骤2：在 GameScene 中切换模式
void GameScene::switchGameMode(GameMode* mode) {
    _gameMode = mode;
    _gameLogic->setGameMode(mode);
}
```

## 资源管理

### 图片资源命名规范
```
res/
├── number/
│   ├── big_black_A.png      # 黑色大A
│   ├── big_red_10.png       # 红色大10
│   ├── small_black_2.png    # 黑色小2
│   └── ...
└── suits/
    ├── club.png            # 梅花
    ├── diamond.png         # 方块
    ├── heart.png           # 红心
    └── spade.png           # 黑桃
```

### 资源加载策略
- 按需加载：游戏开始时加载基础资源
- 缓存机制：已加载的图片资源缓存复用
- 内存管理：及时释放不再使用的资源

## 性能优化

### 1. 渲染优化
- 使用精灵批处理（SpriteBatchNode）
- 减少绘制调用（Draw Call）
- 使用纹理图集（Texture Atlas）

### 2. 内存优化
- 对象池：卡牌对象复用
- 资源卸载：场景切换时清理资源
- 智能指针：自动内存管理

### 3. 逻辑优化
- 空间换时间：缓存匹配结果
- 延迟计算：非关键逻辑延后执行
- 事件驱动：减少不必要的更新

## 测试策略

### 单元测试
```cpp
TEST(CardLogicTest, MatchRule) {
    Card card1(1, SUIT_HEART, RANK_3);
    Card card2(2, SUIT_SPADE, RANK_4);
    EXPECT_TRUE(card1.canMatchWith(card2)); // 3和4相差1
    EXPECT_FALSE(card1.canMatchWith(card1)); // 相同点数不能匹配
}
```

### 集成测试
- 游戏流程测试：从开始到结束的完整流程
- 回退系统测试：连续多次回退的正确性
- 边界条件测试：空牌堆、满牌堆等特殊情况

### 性能测试
- 帧率测试：确保 60 FPS
- 内存测试：监控内存泄漏
- 压力测试：大量卡牌同时操作

## 部署方案

### Windows 平台
- 使用 CMake 生成 Visual Studio 解决方案
- 支持 Debug/Release 配置
- 包含必要的运行时库

### 跨平台支持（未来扩展）
- Android：使用 Android Studio 构建
- iOS：使用 Xcode 构建
- Web：使用 Emscripten 编译为 WebAssembly

## 总结
本项目采用 MVC 架构，实现了需求中的所有功能，并具有良好的扩展性。代码结构清晰，便于维护和扩展，符合截图中的技术要求。