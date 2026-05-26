#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "cocos2d.h"
#include "CardData.h"

USING_NS_CC;

// 卡牌精灵：负责卡牌的可视化展示和动画
class CardView : public Node {
public:
    static CardView* create(int cardId, CardSuit suit, CardRank rank, bool faceUp = true);
    
    // 设置卡牌状态
    void setFaceUp(bool faceUp);
    bool isFaceUp() const { return _faceUp; }
    
    // 获取卡牌数据
    int getCardId() const { return _cardId; }
    CardSuit getCardSuit() const { return _suit; }
    CardRank getCardRank() const { return _rank; }
    
    // 动画方法
    void flipCard(std::function<void()> callback = nullptr);
    void moveToPosition(const Vec2& targetPos, std::function<void()> callback = nullptr);
    void playMatchAnimation(std::function<void()> callback = nullptr);
    void playShakeAnimation();
    
    // 初始化和设置
    virtual bool init(int cardId, CardSuit suit, CardRank rank, bool faceUp);
    
private:
    int _cardId;
    CardSuit _suit;
    CardRank _rank;
    bool _faceUp;
    
    // 内部方法
    void updateCardDisplay();
};

#endif // __CARD_VIEW_H__