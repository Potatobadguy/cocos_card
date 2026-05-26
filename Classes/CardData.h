#ifndef __CARD_DATA_H__
#define __CARD_DATA_H__

#include <vector>
#include <string>
#include <stack>
#include <algorithm>

// 卡牌花色枚举
enum CardSuit {
    SUIT_CLUB = 0,    // 梅花
    SUIT_DIAMOND,     // 方块
    SUIT_HEART,       // 红心
    SUIT_SPADE        // 黑桃
};

// 卡牌点数枚举 (A=1, J=11, Q=12, K=13)
enum CardRank {
    RANK_A = 1,
    RANK_2 = 2,
    RANK_3 = 3,
    RANK_4 = 4,
    RANK_5 = 5,
    RANK_6 = 6,
    RANK_7 = 7,
    RANK_8 = 8,
    RANK_9 = 9,
    RANK_10 = 10,
    RANK_J = 11,
    RANK_Q = 12,
    RANK_K = 13
};

// 卡牌状态
enum CardStatus {
    STATE_COVERED,    // 覆盖状态
    STATE_OPEN,       // 翻开状态
    STATE_IN_HAND,    // 在手牌区
    STATE_IN_DECK,    // 在桌面牌区
    STATE_MATCHED     // 已匹配
};

// 操作类型
enum OperationType {
    OP_DRAW,          // 抽牌
    OP_MATCH,         // 匹配消除
    OP_SWAP_HAND      // 手牌区换牌
};

// 操作记录
struct OperationRecord {
    OperationType type;
    int cardId1;      // 操作涉及的第一张牌ID
    int cardId2;      // 操作涉及的第二张牌ID (如有)
    int oldPosition;  // 旧位置
    int newPosition;  // 新位置
};

// 卡牌数据模型
class Card {
public:
    Card(int id, CardSuit suit, CardRank rank, CardStatus state = STATE_COVERED);
    
    int getId() const { return _id; }
    CardSuit getSuit() const { return _suit; }
    CardRank getRank() const { return _rank; }
    CardStatus getState() const { return _state; }
    int getPosition() const { return _position; }
    
    void setState(CardStatus state) { _state = state; }
    void setPosition(int position) { _position = position; }
    
    std::string getSuitName() const;
    std::string getRankName() const;
    std::string getImageName() const;
    
    bool canMatchWith(const Card& other) const;
    
private:
    int _id;           // 唯一ID
    CardSuit _suit;    // 花色
    CardRank _rank;    // 点数
    CardStatus _state;  // 状态
    int _position;     // 位置索引
};

// 游戏状态数据
class GameState {
public:
    GameState();
    
    // 卡牌管理
    void addCard(CardSuit suit, CardRank rank, CardStatus state);
    Card* getCard(int id);
    const Card* getCard(int id) const;
    
    // 区域管理
    void addCardToDeck(int cardId);
    void addCardToHand(int cardId);
    void removeCardFromDeck(int cardId);
    void removeCardFromHand(int cardId);
    void moveHandCardToTop(int cardId);  // 将手牌移到顶部
    void clearHandCards();              // 清空手牌列表（不删除卡牌数据）
    
    // 获取区域中的卡牌
    std::vector<int> getDeckCards() const { return _deckCards; }
    std::vector<int> getHandCards() const { return _handCards; }
    int getTopHandCard() const;
    int getBottomHandCard() const;
    
    // 操作记录
    void recordOperation(OperationType type, int cardId1, int cardId2 = -1, int oldPos = -1, int newPos = -1);
    bool canUndo() const { return !_operationHistory.empty(); }
    OperationRecord undo();
    
    // 清空所有数据（复用同一对象）
    void clear();
    
    // 游戏状态
    bool isGameOver() const { return _deckCards.empty() && _handCards.empty(); }
    int getScore() const { return _score; }
    void addScore(int points) { _score += points; }
    
private:
    std::vector<Card> _allCards;          // 所有卡牌
    std::vector<int> _deckCards;          // 桌面牌区卡牌ID
    std::vector<int> _handCards;          // 手牌区卡牌ID
    std::stack<OperationRecord> _operationHistory; // 操作历史栈
    int _nextCardId;                      // 下一个卡牌ID
    int _score;                           // 游戏分数
    
    int generateCardId() { return _nextCardId++; }
};

#endif // __CARD_DATA_H__
