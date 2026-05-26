#include "CardView.h"
#include "CardData.h"
#include <string>

using namespace std;
using namespace cocos2d;

// 静态辅助：获取花色符号
static string getSuitSymbol(CardSuit suit) {
    switch (suit) {
        case SUIT_CLUB:    return "\u2663";  // ♣
        case SUIT_DIAMOND: return "\u2666";  // ♦
        case SUIT_HEART:   return "\u2665";  // ♥
        case SUIT_SPADE:   return "\u2660";  // ♠
        default: return "?";
    }
}

// 静态辅助：获取点数字符串
static string getRankString(CardRank rank) {
    switch (rank) {
        case RANK_A: return "A";
        case RANK_2: return "2";
        case RANK_3: return "3";
        case RANK_4: return "4";
        case RANK_5: return "5";
        case RANK_6: return "6";
        case RANK_7: return "7";
        case RANK_8: return "8";
        case RANK_9: return "9";
        case RANK_10: return "10";
        case RANK_J: return "J";
        case RANK_Q: return "Q";
        case RANK_K: return "K";
        default: return "?";
    }
}

// 静态辅助：获取卡牌颜色
static Color4B getCardColor(CardSuit suit) {
    if (suit == SUIT_HEART || suit == SUIT_DIAMOND) {
        return Color4B::RED;
    }
    return Color4B::BLACK;
}

CardView* CardView::create(int cardId, CardSuit suit, CardRank rank, bool faceUp) {
    CardView* view = new CardView();
    if (view->init(cardId, suit, rank, faceUp)) {
        view->autorelease();
        return view;
    }
    delete view;
    return nullptr;
}

bool CardView::init(int cardId, CardSuit suit, CardRank rank, bool faceUp) {
    if (!Node::init()) {
        return false;
    }
    
    _cardId = cardId;
    _suit = suit;
    _rank = rank;
    _faceUp = faceUp;
    
    float cardW = 120.0f;
    float cardH = 160.0f;
    
    // === 牌背层（蓝色花纹背景） ===
    auto backDraw = DrawNode::create();
    backDraw->drawSolidRect(Vec2(-cardW/2, -cardH/2), Vec2(cardW/2, cardH/2), Color4F(0.1f, 0.3f, 0.6f, 1.0f));
    backDraw->drawRect(Vec2(-cardW/2, -cardH/2), Vec2(cardW/2, cardH/2), Color4F::WHITE);
    // 牌背花纹（十字交叉线）
    backDraw->drawLine(Vec2(-cardW/2, -cardH/2), Vec2(cardW/2, cardH/2), Color4F(0.3f, 0.5f, 0.8f, 1.0f));
    backDraw->drawLine(Vec2(cardW/2, -cardH/2), Vec2(-cardW/2, cardH/2), Color4F(0.3f, 0.5f, 0.8f, 1.0f));
    backDraw->setVisible(!faceUp);
    this->addChild(backDraw, 0, "cardBack");
    
    // === 牌面层（白色底面 + 文字） ===
    auto faceNode = Node::create();
    faceNode->setVisible(faceUp);
    this->addChild(faceNode, 1, "cardFace");
    
    // 白色底面 + 黑色边框
    auto faceBg = DrawNode::create();
    faceBg->drawSolidRect(Vec2(-cardW/2, -cardH/2), Vec2(cardW/2, cardH/2), Color4F::WHITE);
    faceBg->drawRect(Vec2(-cardW/2 + 2, -cardH/2 + 2), Vec2(cardW/2 - 2, cardH/2 - 2), Color4F::BLACK);
    faceNode->addChild(faceBg);
    
    Color4B cardColor = getCardColor(suit);
    Color4B textColor(cardColor.r, cardColor.g, cardColor.b, 255);
    string suitSym = getSuitSymbol(suit);
    string rankStr = getRankString(rank);
    
    // 左上角：小号点数 + 花色
    auto cornerLabel = Label::createWithSystemFont(rankStr + suitSym, "Arial", 18);
    cornerLabel->setAnchorPoint(Vec2(0, 1));
    cornerLabel->setPosition(Vec2(-cardW/2 + 8, cardH/2 - 8));
    cornerLabel->setTextColor(textColor);
    faceNode->addChild(cornerLabel);
    
    // 右下角：倒置的小号点数 + 花色
    auto cornerLabel2 = Label::createWithSystemFont(rankStr + suitSym, "Arial", 18);
    cornerLabel2->setAnchorPoint(Vec2(1, 0));
    cornerLabel2->setPosition(Vec2(cardW/2 - 35, -cardH/2 + 30));
    cornerLabel2->setTextColor(textColor);
    cornerLabel2->setRotation(180);
    faceNode->addChild(cornerLabel2);
    
    // 中央：大号点数（上半部分）
    auto centerRankLabel = Label::createWithSystemFont(rankStr, "Arial", 40);
    centerRankLabel->setPosition(Vec2(0, 5));
    centerRankLabel->setTextColor(textColor);
    faceNode->addChild(centerRankLabel);
    
    // 中央：大号花色符号（下半部分）
    auto centerSuitLabel = Label::createWithSystemFont(suitSym, "Arial", 36);
    centerSuitLabel->setPosition(Vec2(0, -35));
    centerSuitLabel->setTextColor(textColor);
    faceNode->addChild(centerSuitLabel);
    
    // 设置内容大小
    this->setContentSize(Size(cardW, cardH));
    
    return true;
}

void CardView::setFaceUp(bool faceUp) {
    if (_faceUp == faceUp) {
        return;
    }
    
    _faceUp = faceUp;
    updateCardDisplay();
}

void CardView::updateCardDisplay() {
    auto* backNode = this->getChildByName("cardBack");
    auto* faceNode = this->getChildByName("cardFace");
    if (backNode) backNode->setVisible(!_faceUp);
    if (faceNode) faceNode->setVisible(_faceUp);
}

void CardView::flipCard(function<void()> callback) {
    // 创建翻转动画
    auto flipAction = Sequence::create(
        ScaleTo::create(0.15f, 0.0f, 1.0f),
        CallFunc::create([this]() {
            this->setFaceUp(!_faceUp);
        }),
        ScaleTo::create(0.15f, 1.0f, 1.0f),
        nullptr
    );
    
    if (callback) {
        this->runAction(Sequence::create(flipAction, CallFunc::create(callback), nullptr));
    } else {
        this->runAction(flipAction);
    }
}

void CardView::moveToPosition(const Vec2& targetPos, function<void()> callback) {
    // 简单的 MoveTo 动画
    auto moveAction = MoveTo::create(0.3f, targetPos);
    
    if (callback) {
        this->runAction(Sequence::create(moveAction, CallFunc::create(callback), nullptr));
    } else {
        this->runAction(moveAction);
    }
}

void CardView::playMatchAnimation(function<void()> callback) {
    // 匹配成功动画：缩放+淡出
    auto matchAction = Sequence::create(
        Spawn::create(
            ScaleTo::create(0.2f, 1.2f),
            FadeOut::create(0.2f),
            nullptr
        ),
        CallFunc::create([this]() {
            this->removeFromParent();
        }),
        nullptr
    );
    
    if (callback) {
        this->runAction(Sequence::create(matchAction, CallFunc::create(callback), nullptr));
    } else {
        this->runAction(matchAction);
    }
}

void CardView::playShakeAnimation() {
    // 轻微摇晃动画（表示无效操作）
    auto shakeAction = Sequence::create(
        MoveBy::create(0.05f, Vec2(5, 0)),
        MoveBy::create(0.05f, Vec2(-10, 0)),
        MoveBy::create(0.05f, Vec2(5, 0)),
        nullptr
    );
    
    this->runAction(shakeAction);
}