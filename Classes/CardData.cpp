#include "CardData.h"
#include <string>
#include <sstream>
#include <algorithm>
#include <cstdlib>

using namespace std;

// Card 类实现
Card::Card(int id, CardSuit suit, CardRank rank, CardStatus state)
    : _id(id), _suit(suit), _rank(rank), _state(state), _position(-1) {
}

string Card::getSuitName() const {
    switch (_suit) {
        case SUIT_CLUB: return "club";
        case SUIT_DIAMOND: return "diamond";
        case SUIT_HEART: return "heart";
        case SUIT_SPADE: return "spade";
        default: return "unknown";
    }
}

string Card::getRankName() const {
    switch (_rank) {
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

string Card::getImageName() const {
    stringstream ss;
    
    // 根据点数大小选择图片大小
    string sizePrefix = (_rank >= RANK_10 || _rank == RANK_A) ? "big_" : "small_";
    
    // 根据花色选择颜色
    string colorSuffix = (_suit == SUIT_HEART || _suit == SUIT_DIAMOND) ? "_red" : "_black";
    
    ss << sizePrefix << getRankName() << colorSuffix << ".png";
    return ss.str();
}

bool Card::canMatchWith(const Card& other) const {
    // 匹配规则：点数相差1（±1）
    int diff = abs((int)_rank - (int)other._rank);
    return (diff == 1);
}

// GameState 类实现
GameState::GameState() : _nextCardId(0), _score(0) {
}

void GameState::clear() {
    _allCards.clear();
    _deckCards.clear();
    _handCards.clear();
    while (!_operationHistory.empty()) {
        _operationHistory.pop();
    }
    _nextCardId = 0;
    _score = 0;
}

void GameState::addCard(CardSuit suit, CardRank rank, CardStatus state) {
    int id = generateCardId();
    Card card(id, suit, rank, state);
    _allCards.push_back(card);
    // 返回卡牌ID给调用者使用
}

Card* GameState::getCard(int id) {
    for (auto& card : _allCards) {
        if (card.getId() == id) {
            return &card;
        }
    }
    return nullptr;
}

const Card* GameState::getCard(int id) const {
    for (const auto& card : _allCards) {
        if (card.getId() == id) {
            return &card;
        }
    }
    return nullptr;
}

void GameState::addCardToDeck(int cardId) {
    _deckCards.push_back(cardId);
    if (Card* card = getCard(cardId)) {
        card->setState(STATE_IN_DECK);
    }
}

void GameState::addCardToHand(int cardId) {
    _handCards.push_back(cardId);
    if (Card* card = getCard(cardId)) {
        card->setState(STATE_IN_HAND);
    }
}

void GameState::removeCardFromDeck(int cardId) {
    _deckCards.erase(
        remove(_deckCards.begin(), _deckCards.end(), cardId),
        _deckCards.end()
    );
}

void GameState::removeCardFromHand(int cardId) {
    _handCards.erase(
        remove(_handCards.begin(), _handCards.end(), cardId),
        _handCards.end()
    );
}

int GameState::getTopHandCard() const {
    if (_handCards.empty()) {
        return -1;
    }
    return _handCards.back();
}

int GameState::getBottomHandCard() const {
    if (_handCards.empty()) {
        return -1;
    }
    return _handCards.front();
}

void GameState::moveHandCardToTop(int cardId) {
    auto it = std::find(_handCards.begin(), _handCards.end(), cardId);
    if (it != _handCards.end()) {
        _handCards.erase(it);
        _handCards.push_back(cardId);
    }
}

void GameState::clearHandCards() {
    _handCards.clear();
}

void GameState::recordOperation(OperationType type, int cardId1, int cardId2, int oldPos, int newPos) {
    OperationRecord record;
    record.type = type;
    record.cardId1 = cardId1;
    record.cardId2 = cardId2;
    record.oldPosition = oldPos;
    record.newPosition = newPos;
    
    _operationHistory.push(record);
}

OperationRecord GameState::undo() {
    if (_operationHistory.empty()) {
        return OperationRecord();
    }
    
    OperationRecord record = _operationHistory.top();
    _operationHistory.pop();
    return record;
}
