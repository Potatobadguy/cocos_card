#ifndef __CARD_LOGIC_H__
#define __CARD_LOGIC_H__

#include "CardData.h"
#include <functional>

// 游戏逻辑控制器
class CardLogic {
public:
    CardLogic(GameState* gameState);
    
    // 游戏初始化
    void initializeGame();
    void setupTestCards(); // 设置测试用卡牌
    
    // 游戏操作
    bool canDrawCard() const;
    bool drawCard();  // 从备用牌堆抽牌到手牌区顶部
    
    bool canMatchCard(int deckCardId) const;
    bool matchCard(int deckCardId);  // 匹配桌面牌和手牌区顶部牌
    
    bool canSwapHandCard(int handCardId) const;
    bool swapHandCard(int handCardId);  // 手牌区换牌
    
    // 回退功能
    bool canUndo() const;
    bool undo();
    
    // 游戏状态查询
    bool isGameOver() const;
    int getScore() const;
    int getTopHandCardId() const;
    int getBottomCardId() const;
    std::vector<int> getDeckCardIds() const;
    std::vector<int> getHandCardIds() const;
    
    // 事件回调
    using OperationCallback = std::function<void(OperationType, int, int)>;
    void setOperationCallback(OperationCallback callback) { _operationCallback = callback; }
    
private:
    GameState* _gameState;
    std::vector<Card> _reserveCards;  // 备用牌堆
    OperationCallback _operationCallback;
    
    // 内部辅助方法
    void shuffleReserveCards();
    int drawFromReserve();
    void notifyOperation(OperationType type, int cardId1, int cardId2 = -1);
    
    // 回退操作的具体实现
    bool undoDraw(const OperationRecord& record);
    bool undoMatch(const OperationRecord& record);
    bool undoSwap(const OperationRecord& record);
};

#endif // __CARD_LOGIC_H__