#include "CardLogic.h"
#include <algorithm>
#include <random>
#include <chrono>

using namespace std;

// 辅助函数：生成随机数
int randomInt(int min, int max) {
    static mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

CardLogic::CardLogic(GameState* gameState) 
    : _gameState(gameState) {
}

void CardLogic::initializeGame() {
    // 清空所有卡牌（如果已经存在则先清理）
    if (_gameState != nullptr) {
        // 清理现有状态
    }
    _reserveCards.clear();
    
    // 创建一副完整的扑克牌 (52张)
    for (int suit = SUIT_CLUB; suit <= SUIT_SPADE; suit++) {
        for (int rank = RANK_A; rank <= RANK_K; rank++) {
            _reserveCards.push_back(Card(-1, (CardSuit)suit, (CardRank)rank, STATE_COVERED));
        }
    }
    
    shuffleReserveCards();
    
    // 初始设置：手牌区有3张牌，桌面牌区有若干张牌
    setupTestCards();
}

void CardLogic::setupTestCards() {
    // 确保 _gameState 存在
    if (_gameState == nullptr) {
        _gameState = new GameState();
    }
    
    // 清空现有卡牌（复用同一对象，不创建新 GameState）
    _gameState->clear();
    
    // 添加测试卡牌（根据需求文档）
    // 手牌区: 3♣, A♥, 4♣ (ID: 0,1,2)
    _gameState->addCard(SUIT_CLUB, RANK_3, STATE_IN_HAND);
    _gameState->addCard(SUIT_HEART, RANK_A, STATE_IN_HAND);
    _gameState->addCard(SUIT_CLUB, RANK_4, STATE_IN_HAND);
    
    // 添加到手牌区（注意顺序：3♣, A♥, 4♣）
    _gameState->addCardToHand(0);
    _gameState->addCardToHand(1);
    _gameState->addCardToHand(2);
    
    // 桌面牌区: K♣, 3♣, 3♦, 3♠, 2♠ (ID: 3,4,5,6,7)
    _gameState->addCard(SUIT_CLUB, RANK_K, STATE_IN_DECK);
    _gameState->addCard(SUIT_CLUB, RANK_3, STATE_IN_DECK);
    _gameState->addCard(SUIT_DIAMOND, RANK_3, STATE_IN_DECK);
    _gameState->addCard(SUIT_SPADE, RANK_3, STATE_IN_DECK);
    _gameState->addCard(SUIT_SPADE, RANK_2, STATE_IN_DECK);
    
    // 添加到桌面牌区
    _gameState->addCardToDeck(3);
    _gameState->addCardToDeck(4);
    _gameState->addCardToDeck(5);
    _gameState->addCardToDeck(6);
    _gameState->addCardToDeck(7);
}

void CardLogic::shuffleReserveCards() {
    random_shuffle(_reserveCards.begin(), _reserveCards.end());
}

int CardLogic::drawFromReserve() {
    if (_reserveCards.empty()) {
        return -1;
    }
    
    Card card = _reserveCards.back();
    _reserveCards.pop_back();
    
    // 添加到游戏状态
    int id = _gameState->getScore(); // 临时使用分数作为ID
    // 这里应该调用 _gameState->addCard，但需要修改接口
    return id;
}

bool CardLogic::canDrawCard() const {
    return !_reserveCards.empty();
}

bool CardLogic::drawCard() {
    if (!canDrawCard()) {
        return false;
    }
    
    int cardId = drawFromReserve();
    if (cardId == -1) {
        return false;
    }
    
    // 记录操作
    _gameState->recordOperation(OP_DRAW, cardId, -1, -1, 0);
    notifyOperation(OP_DRAW, cardId);
    
    return true;
}

bool CardLogic::canMatchCard(int deckCardId) const {
    int topHandId = getTopHandCardId();
    if (topHandId == -1) {
        return false;
    }
    
    const Card* deckCard = _gameState->getCard(deckCardId);
    const Card* handCard = _gameState->getCard(topHandId);
    
    if (!deckCard || !handCard) {
        return false;
    }
    
    // 检查匹配规则：点数相差1
    return handCard->canMatchWith(*deckCard);
}

bool CardLogic::matchCard(int deckCardId) {
    if (!canMatchCard(deckCardId)) {
        return false;
    }
    
    int topHandId = getTopHandCardId();
    
    // 记录操作
    _gameState->recordOperation(OP_MATCH, deckCardId, topHandId, 0, 0);
    notifyOperation(OP_MATCH, deckCardId, topHandId);
    
    // 从桌面牌区移除
    _gameState->removeCardFromDeck(deckCardId);
    
    // 添加到手牌区顶部
    _gameState->removeCardFromHand(topHandId);
    _gameState->addCardToHand(deckCardId);
    
    // 更新分数
    _gameState->addScore(10);
    
    return true;
}

bool CardLogic::canSwapHandCard(int handCardId) const {
    // 可以交换手牌区的任何牌
    const Card* card = _gameState->getCard(handCardId);
    return card && card->getState() == STATE_IN_HAND;
}

bool CardLogic::swapHandCard(int handCardId) {
    if (!canSwapHandCard(handCardId)) {
        return false;
    }
    
    int topHandId = getTopHandCardId();
    if (handCardId == topHandId) {
        return false; // 不能和自己交换
    }
    
    // 记录操作（用于回退）
    _gameState->recordOperation(OP_SWAP_HAND, handCardId, topHandId, 0, 0);
    notifyOperation(OP_SWAP_HAND, handCardId, topHandId);
    
    // 实际交换：将选中的牌移到手牌区顶部
    _gameState->moveHandCardToTop(handCardId);
    
    return true;
}

bool CardLogic::canUndo() const {
    return _gameState->canUndo();
}

bool CardLogic::undo() {
    if (!canUndo()) {
        return false;
    }
    
    OperationRecord record = _gameState->undo();
    
    switch (record.type) {
        case OP_DRAW:
            return undoDraw(record);
        case OP_MATCH:
            return undoMatch(record);
        case OP_SWAP_HAND:
            return undoSwap(record);
        default:
            return false;
    }
}

bool CardLogic::undoDraw(const OperationRecord& record) {
    int cardId = record.cardId1;
    if (cardId >= 0) {
        _gameState->removeCardFromHand(cardId);
        notifyOperation(OP_DRAW, cardId);
    }
    return true;
}

bool CardLogic::undoMatch(const OperationRecord& record) {
    int deckCardId = record.cardId1;
    int oldHandCardId = record.cardId2;
    
    // 反向操作：从手牌移除 deckCardId，加回牌区；恢复 oldHandCardId 到手牌顶部
    _gameState->removeCardFromHand(deckCardId);
    _gameState->addCardToDeck(deckCardId);
    
    // 恢复原顶部牌到手牌区
    _gameState->addCardToHand(oldHandCardId);
    
    // 更新状态
    if (Card* card = _gameState->getCard(deckCardId)) {
        card->setState(STATE_IN_DECK);
    }
    if (Card* card = _gameState->getCard(oldHandCardId)) {
        card->setState(STATE_IN_HAND);
    }
    
    _gameState->addScore(-10);
    notifyOperation(OP_MATCH, deckCardId, oldHandCardId);
    return true;
}

bool CardLogic::undoSwap(const OperationRecord& record) {
    // 回退手牌交换：将 cardId1（已移到顶部的牌）移回底部
    int cardId = record.cardId1;
    
    // 使用 GameState 的方法来操作
    _gameState->removeCardFromHand(cardId);
    // 插入到底部：先获取所有手牌，再重建顺序
    auto handCards = _gameState->getHandCards();
    _gameState->clearHandCards();
    _gameState->addCardToHand(cardId); // 先添加要移到底部的牌
    for (int id : handCards) {
        _gameState->addCardToHand(id); // 然后添加其余牌
    }
    
    notifyOperation(OP_SWAP_HAND, cardId, -1);
    return true;
}

bool CardLogic::isGameOver() const {
    return _gameState->isGameOver();
}

int CardLogic::getScore() const {
    return _gameState->getScore();
}

int CardLogic::getTopHandCardId() const {
    return _gameState->getTopHandCard();
}

int CardLogic::getBottomCardId() const {
    return _gameState->getBottomHandCard();
}

vector<int> CardLogic::getDeckCardIds() const {
    return _gameState->getDeckCards();
}

vector<int> CardLogic::getHandCardIds() const {
    return _gameState->getHandCards();
}

void CardLogic::notifyOperation(OperationType type, int cardId1, int cardId2) {
    if (_operationCallback) {
        _operationCallback(type, cardId1, cardId2);
    }
}
