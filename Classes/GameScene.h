#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include "cocos2d.h"
#include "CardData.h"
#include "CardLogic.h"
#include "CardView.h"
#include <vector>
#include <map>

USING_NS_CC;

class GameScene : public Scene {
public:
    static Scene* createScene();
    virtual bool init() override;
    CREATE_FUNC(GameScene);
    
    // 场景生命周期
    virtual void onEnter() override;
    virtual void onExit() override;
    
private:
    // 游戏逻辑和数据
    GameState* _gameState;
    CardLogic* _gameLogic;
    
    // 视图组件
    Layer* _deckLayer;      // 桌面牌区
    Layer* _handLayer;      // 手牌区
    Menu* _controlMenu;     // 控制按钮菜单
    
    // 卡牌视图映射
    std::map<int, CardView*> _cardViews;
    
    // 游戏区域尺寸
    Size _deckAreaSize;     // 主牌区尺寸: 1080 * 1500
    Size _handAreaSize;     // 堆牌区尺寸: 1080 * 580
    Size _windowSize;       // 窗口大小: 1080 * 2080
    
    // 布局参数
    Vec2 _deckAreaOrigin;
    Vec2 _handAreaOrigin;
    float _cardSpacing;
    
    // 初始化方法
    void initGameLogic();
    void initUI();
    void initTestCards();
    void setupLayout();
    
    // 卡牌管理
    CardView* createCardView(int cardId, CardSuit suit, CardRank rank, bool faceUp = true);
    void addCardToDeckView(int cardId, CardView* cardView);
    void addCardToHandView(int cardId, CardView* cardView);
    void removeCardView(int cardId);
    void updateCardPositions();
    
    // 事件处理
    void onCardTouched(Ref* sender);
    void onUndoTouched(Ref* sender);
    void onDrawTouched(Ref* sender);
    void onRestartTouched(Ref* sender);
    
    // 游戏操作
    void handleCardClick(int cardId);
    void performCardMatch(int deckCardId);
    void performHandSwap(int handCardId);
    void performUndo();
    void performDraw();
    
    // 动画回调
    void onCardMoveComplete(int cardId);
    void onMatchComplete(int deckCardId, int handCardId);
    
    // 工具方法
    Vec2 getDeckPosition(int index) const;
    Vec2 getHandPosition(int index) const;
    void showMessage(const std::string& message, float duration = 2.0f);
    
    // 调试和测试
    void logGameState();
};

#endif // __GAME_SCENE_H__