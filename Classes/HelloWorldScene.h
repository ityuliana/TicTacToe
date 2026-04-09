#pragma once
#include "cocos2d.h"
USING_NS_CC;

class HelloWorld : public Layer {
public:
    static Scene* createScene();
    bool init() override;
    CREATE_FUNC(HelloWorld);

private:
    enum class Player { None, X, O };

    struct WinResult { int start, end; };

    Player board[9]{};
    Player current = Player::X;
    int moveCount = 0;
    bool inputLocked = false;

    bool makeMove(int cell);
    bool checkWin(WinResult& out) const;
    bool isDraw() const;
    void nextTurn();
    void resetGame();

    DrawNode* drawNode = nullptr;
    Vec2 positions[9];
    float cellHalfSize = 0.0f;

    int  getCellAt(float x, float y) const;
    void onMouseDown(Event* event);
    void drawSymbol(Vec2 pos, Player player);
    void drawGrid(float left, float bottom, float size, float step);
    void showWinLine(Vec2 start, Vec2 end);
    void showDrawMessage();
    void showRestartButton();
};