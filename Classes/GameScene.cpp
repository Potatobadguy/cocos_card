#include "GameScene.h"
#include "cocos2d.h"
#include <string>
#include <sstream>
#include <memory>

using namespace std;
using namespace cocos2d;

Scene* GameScene::createScene() {
    return GameScene::create();
}

bool GameScene::init() {
    if (!Scene::init()) {
        return false;
    }
    
    // 设置设计分辨率
    _windowSize = Size(1080, 2080);
    _deckAreaSize = Size(1080, 1500);
    _handAreaSize = Size(1080, 580);
    
    // 计算区域原点
    _deckAreaOrigin = Vec2(0, _handAreaSize.height);
    _handAreaOrigin = Vec2::ZERO;
    
    _cardSpacing = 20.0f;
    
    // 初始化游戏逻辑
    initGameLogic();
    
    // 初始化UI
    initUI();
    
    // 设置测试卡牌
    initTestCards();
    
    // 更新卡牌位置
    updateCardPositions();
    
    return true;
}

void GameScene::onEnter() {
    Scene::onEnter();
    logGameState();
}

void GameScene::onExit() {
    Scene::onExit();
}

void GameScene::initGameLogic() {
    _gameState = new GameState();
    _gameLogic = new CardLogic(_gameState);
    _gameLogic->initializeGame();
}

void GameScene::initUI() {
    // 创建背景 - 棕色桌面
    auto background = LayerColor::create(Color4B(139, 69, 19, 255));
    this->addChild(background);
    
    // 创建桌面牌区背景 - 浅棕色
    auto deckBackground = LayerColor::create(Color4B(160, 120, 80, 255), 
                                            _deckAreaSize.width, _deckAreaSize.height);
    deckBackground->setPosition(_deckAreaOrigin);
    this->addChild(deckBackground);
    
    // 创建手牌区背景 - 紫色
    auto handBackground = LayerColor::create(Color4B(128, 0, 128, 255),
                                            _handAreaSize.width, _handAreaSize.height);
    handBackground->setPosition(_handAreaOrigin);
    this->addChild(handBackground);
    
    // 创建桌面牌层
    _deckLayer = Layer::create();
    _deckLayer->setContentSize(_deckAreaSize);
    _deckLayer->setPosition(_deckAreaOrigin);
    this->addChild(_deckLayer);
    
    // 创建手牌层
    _handLayer = Layer::create();
    _handLayer->setContentSize(_handAreaSize);
    _handLayer->setPosition(_handAreaOrigin);
    this->addChild(_handLayer);
    
    // 创建控制按钮
    _controlMenu = Menu::create();
    _controlMenu->setPosition(Vec2::ZERO);
    this->addChild(_controlMenu);
    
    // 回退按钮
    auto undoButton = MenuItemLabel::create(
        Label::createWithSystemFont("回退", "Arial", 36),
        CC_CALLBACK_1(GameScene::onUndoTouched, this)
    );
    undoButton->setPosition(Vec2(_windowSize.width - 100, 100));
    
    _controlMenu->addChild(undoButton);
    
    // 添加手牌区标签：当前牌
    auto currentLabel = Label::createWithSystemFont("当前牌", "Arial", 24);
    currentLabel->setPosition(Vec2(_handAreaSize.width * 0.5f, _handAreaSize.height * 0.85f));
    currentLabel->setTextColor(Color4B::YELLOW);
    this->addChild(currentLabel);
    
    // 添加手牌区标签：手牌堆
    auto candidateLabel = Label::createWithSystemFont("手牌堆", "Arial", 24);
    candidateLabel->setPosition(Vec2(_handAreaSize.width * 0.5f, _handAreaSize.height * 0.15f));
    candidateLabel->setTextColor(Color4B(0, 255, 255, 255)); // CYAN
    this->addChild(candidateLabel);
    
    // 添加桌面牌区标签
    auto deckLabel = Label::createWithSystemFont("桌面牌区", "Arial", 28);
    deckLabel->setPosition(Vec2(_deckAreaSize.width / 2, _deckAreaSize.height - 50));
    deckLabel->setTextColor(Color4B::WHITE);
    this->addChild(deckLabel);
}

void GameScene::initTestCards() {
    // 获取逻辑层已创建的卡牌ID（initializeGame 已经调用了 setupTestCards）
    auto handCards = _gameLogic->getHandCardIds();
    auto deckCards = _gameLogic->getDeckCardIds();
    
    // 创建手牌区卡牌视图 (3♣, A♥, 4♣)
    for (size_t i = 0; i < handCards.size(); i++) {
        int cardId = handCards[i];
        const Card* card = _gameState->getCard(cardId);
        if (card) {
            auto cardView = createCardView(cardId, card->getSuit(), card->getRank(), true);
            addCardToHandView(cardId, cardView);
        }
    }
    
    // 创建桌面牌区卡牌视图 (K♣, 3♣, 3♦, 3♠, 2♠)
    for (size_t i = 0; i < deckCards.size(); i++) {
        int cardId = deckCards[i];
        const Card* card = _gameState->getCard(cardId);
        if (card) {
            auto cardView = createCardView(cardId, card->getSuit(), card->getRank(), true);
            addCardToDeckView(cardId, cardView);
        }
    }
}

CardView* GameScene::createCardView(int cardId, CardSuit suit, CardRank rank, bool faceUp) {
    auto cardView = CardView::create(cardId, suit, rank, faceUp);
    if (cardView) {
        // 添加点击事件
        auto listener = EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(true);
        listener->onTouchBegan = [cardView](Touch* touch, Event* event) {
            Vec2 nodeSpace = cardView->convertToNodeSpace(touch->getLocation());
            Size size = cardView->getContentSize();
            Rect rect(-size.width/2, -size.height/2, size.width, size.height);
            return rect.containsPoint(nodeSpace);
        };
        listener->onTouchEnded = [this, cardView](Touch* touch, Event* event) {
            this->onCardTouched(cardView);
        };
        
        Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, cardView);
    }
    return cardView;
}

void GameScene::addCardToDeckView(int cardId, CardView* cardView) {
    if (cardView && _deckLayer) {
        _deckLayer->addChild(cardView);
        _cardViews[cardId] = cardView;
    }
}

void GameScene::addCardToHandView(int cardId, CardView* cardView) {
    if (cardView && _handLayer) {
        _handLayer->addChild(cardView);
        _cardViews[cardId] = cardView;
    }
}

void GameScene::removeCardView(int cardId) {
    auto it = _cardViews.find(cardId);
    if (it != _cardViews.end()) {
        it->second->removeFromParent();
        _cardViews.erase(it);
    }
}

void GameScene::updateCardPositions() {
    // 更新桌面牌区位置
    auto deckCards = _gameLogic->getDeckCardIds();
    for (size_t i = 0; i < deckCards.size(); i++) {
        auto it = _cardViews.find(deckCards[i]);
        if (it != _cardViews.end()) {
            Vec2 pos = getDeckPosition(i);
            it->second->setPosition(pos);
        }
    }
    
    // 更新手牌区位置
    auto handCards = _gameLogic->getHandCardIds();
    for (size_t i = 0; i < handCards.size(); i++) {
        auto it = _cardViews.find(handCards[i]);
        if (it != _cardViews.end()) {
            Vec2 pos = getHandPosition(i);
            it->second->setPosition(pos);
        }
    }
}

Vec2 GameScene::getDeckPosition(int index) const {
    // 桌面牌区展开布局（扇形散开 - 更分散）
    auto deckCards = _gameLogic->getDeckCardIds();
    int totalCards = (int)deckCards.size();
    if (totalCards <= 0) return Vec2(_deckAreaSize.width / 2, _deckAreaSize.height * 0.5f);
    
    // 扇形展开参数 - 增大了半径和角度跨度
    float centerX = _deckAreaSize.width / 2;
    float centerY = _deckAreaSize.height * 0.5f;
    float radius = 300.0f;
    float startAngle = -40.0f;
    float angleSpan = 100.0f;
    
    float angle;
    if (totalCards == 1) {
        angle = startAngle + angleSpan / 2;
    } else {
        angle = startAngle + (index * angleSpan / (totalCards - 1));
    }
    float rad = angle * 3.14159265f / 180.0f;
    
    float x = centerX + radius * sin(rad);
    float y = centerY + radius * cos(rad) * 0.7f;
    
    if (index >= 0 && index < totalCards) {
        auto it = _cardViews.find(deckCards[index]);
        if (it != _cardViews.end()) {
            float rotation = angle * 0.4f;
            it->second->setRotation(rotation);
        }
    }
    
    return Vec2(x, y);
}

Vec2 GameScene::getHandPosition(int index) const {
    // 手牌区布局：当前牌独立一张（顶部），其余牌合成一堆（底部）
    auto handCards = _gameLogic->getHandCardIds();
    int totalHandCards = (int)handCards.size();
    if (totalHandCards <= 0) return Vec2(_handAreaSize.width * 0.4f, _handAreaSize.height * 0.7f);
    
    int topHandId = _gameLogic->getTopHandCardId();
    
    float x, y;
    
    if (handCards[index] == topHandId) {
        // 当前牌（顶部牌）独立一张，放在上方中央
        x = _handAreaSize.width * 0.5f;
        y = _handAreaSize.height * 0.7f;
    } else {
        // 其余牌合成一堆，放在下方中央（重叠展示）
        x = _handAreaSize.width * 0.5f;
        y = _handAreaSize.height * 0.3f;
        
        // 纵向偏移，让堆叠中的每张牌都露出牌面（可见数字和花色）
        int offsetIndex = 0;
        for (int i = 0; i < totalHandCards; i++) {
            if (handCards[i] == topHandId) continue;
            if (handCards[i] == handCards[index]) break;
            offsetIndex++;
        }
        x += offsetIndex * 40;
        y += offsetIndex * 40;  // 每张错开40px，露出上张牌的牌面数字
    }
    
    return Vec2(x, y);
}

void GameScene::onCardTouched(Ref* sender) {
    CardView* cardView = dynamic_cast<CardView*>(sender);
    if (cardView) {
        handleCardClick(cardView->getCardId());
    }
}

void GameScene::onUndoTouched(Ref* sender) {
    performUndo();
}

void GameScene::onDrawTouched(Ref* sender) {
    performDraw();
}

void GameScene::onRestartTouched(Ref* sender) {
    // 重启游戏
    _gameLogic->initializeGame();
    
    // 清除所有卡牌视图
    for (auto& pair : _cardViews) {
        pair.second->removeFromParent();
    }
    _cardViews.clear();
    
    // 重新初始化测试卡牌
    initTestCards();
    updateCardPositions();
}

void GameScene::handleCardClick(int cardId) {
    // 检查卡牌在哪个区域
    auto deckCards = _gameLogic->getDeckCardIds();
    auto handCards = _gameLogic->getHandCardIds();
    
    // 检查是否在桌面牌区
    if (find(deckCards.begin(), deckCards.end(), cardId) != deckCards.end()) {
        // 尝试匹配
        if (_gameLogic->canMatchCard(cardId)) {
            performCardMatch(cardId);
        } else {
            showMessage("Cannot match this card!");
        }
    }
    // 点击当前牌（顶部牌）时，与手牌堆中第一张牌交换
    else if (find(handCards.begin(), handCards.end(), cardId) != handCards.end()) {
        int topHandId = _gameLogic->getTopHandCardId();
        if (cardId == topHandId && handCards.size() >= 2) {
            // 找到手牌堆中的第一张牌（当前牌之后的）
            int pileCardId = handCards[1]; // 手牌列表中索引1即为堆中第一张
            if (_gameLogic->canSwapHandCard(pileCardId)) {
                performHandSwap(pileCardId);
            }
        }
    }
}

void GameScene::performCardMatch(int deckCardId) {
    int oldTopHandId = _gameLogic->getTopHandCardId();
    
    if (_gameLogic->matchCard(deckCardId)) {
        auto deckCardIt = _cardViews.find(deckCardId);
        auto oldHandCardIt = _cardViews.find(oldTopHandId);
        
        if (deckCardIt != _cardViews.end() && oldHandCardIt != _cardViews.end()) {
            Vec2 targetPos = oldHandCardIt->second->getPosition();
            
            // 将牌从 _deckLayer 移到 _handLayer
            deckCardIt->second->retain();
            deckCardIt->second->removeFromParent();
            _handLayer->addChild(deckCardIt->second);
            deckCardIt->second->release();
            
            // 清除桌面牌区的旋转，让牌在手牌区保持垂直
            deckCardIt->second->setRotation(0);
            
            deckCardIt->second->moveToPosition(targetPos, [this, deckCardId, oldTopHandId]() {
                this->onMatchComplete(deckCardId, oldTopHandId);
            });
        }
    }
}

void GameScene::performHandSwap(int handCardId) {
    int oldTopHandId = _gameLogic->getTopHandCardId();
    
    if (_gameLogic->swapHandCard(handCardId)) {
        auto clickedIt = _cardViews.find(handCardId);
        auto oldTopIt = _cardViews.find(oldTopHandId);
        
        if (clickedIt != _cardViews.end() && oldTopIt != _cardViews.end()) {
            Vec2 clickedOldPos = clickedIt->second->getPosition();
            Vec2 topOldPos = oldTopIt->second->getPosition();
            
            auto completed = std::make_shared<int>(0);
            auto onDone = [this, completed]() {
                (*completed)++;
                if (*completed >= 2) {
                    this->updateCardPositions();
                }
            };
            
            clickedIt->second->moveToPosition(topOldPos, onDone);
            oldTopIt->second->moveToPosition(clickedOldPos, onDone);
        }
        showMessage("Card swapped to top!");
    }
}

void GameScene::performUndo() {
    if (_gameLogic->undo()) {
        for (auto& pair : _cardViews) {
            pair.second->removeFromParent();
        }
        _cardViews.clear();
        initTestCards();
        updateCardPositions();
        showMessage("Undo successful!");
    } else {
        showMessage("Nothing to undo!");
    }
}

void GameScene::performDraw() {
    if (_gameLogic->drawCard()) {
        // 创建新卡牌视图
        int newCardId = _gameLogic->getTopHandCardId();
        // 这里需要根据实际卡牌数据创建视图
        // 暂时只显示消息
        showMessage("Card drawn!");
        updateCardPositions();
    } else {
        showMessage("No cards to draw!");
    }
}

void GameScene::onCardMoveComplete(int cardId) {
    // 卡牌移动完成后的处理
    updateCardPositions();
}

void GameScene::onMatchComplete(int deckCardId, int handCardId) {
    // 匹配完成：移除旧的手牌，更新视图
    removeCardView(handCardId);
    updateCardPositions();
    showMessage("Match successful!");
}

void GameScene::showMessage(const string& message, float duration) {
    auto label = Label::createWithSystemFont(message, "Arial", 32);
    label->setPosition(Vec2(_windowSize.width / 2, _windowSize.height - 100));
    label->setColor(Color3B::YELLOW);
    this->addChild(label);
    
    // 淡出动画
    label->runAction(Sequence::create(
        DelayTime::create(duration),
        FadeOut::create(0.5f),
        RemoveSelf::create(),
        nullptr
    ));
}

void GameScene::logGameState() {
    CCLOG("=== Game State ===");
    CCLOG("Hand Cards: %zu", _gameLogic->getHandCardIds().size());
    CCLOG("Deck Cards: %zu", _gameLogic->getDeckCardIds().size());
    CCLOG("Score: %d", _gameLogic->getScore());
    CCLOG("Top Hand Card: %d", _gameLogic->getTopHandCardId());
    CCLOG("==================");
}