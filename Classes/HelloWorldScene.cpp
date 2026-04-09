#include "HelloWorldScene.h"
#include <algorithm>
USING_NS_CC;

Scene* HelloWorld::createScene() {
    auto scene = Scene::create();
    scene->addChild(HelloWorld::create());
    return scene;
}

bool HelloWorld::init() {
    if (!Layer::init()) return false;

    drawNode = DrawNode::create();
    this->addChild(drawNode, 1);
    this->addChild(LayerColor::create(Color4B(102, 0, 255, 255)), -1);

    auto visibleSize = Director::getInstance()->getVisibleSize();
    auto origin = Director::getInstance()->getVisibleOrigin();

    float size = std::min(visibleSize.width, visibleSize.height) * 0.8f;
    float left = origin.x + (visibleSize.width - size) / 2;
    float bottom = origin.y + (visibleSize.height - size) / 2;
    float step = size / 3.0f;
    cellHalfSize = step * 0.5f;

    int k = 0;
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            positions[k++] = Vec2(left + step * (c + 0.5f),
                bottom + step * (2.5f - r));

    drawGrid(left, bottom, size, step);
    resetGame();

    auto ml = EventListenerMouse::create();
    ml->onMouseDown = CC_CALLBACK_1(HelloWorld::onMouseDown, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(ml, this);

    return true;
}

bool HelloWorld::makeMove(int cell) {
    if (inputLocked || cell < 0 || cell > 8 || board[cell] != Player::None)
        return false;
    board[cell] = current;
    moveCount++;
    return true;
}

bool HelloWorld::checkWin(WinResult& out) const {
    static const int patterns[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };
    for (auto& p : patterns) {
        if (board[p[0]] != Player::None &&
            board[p[0]] == board[p[1]] &&
            board[p[1]] == board[p[2]]) {
            out = { p[0], p[2] };
            return true;
        }
    }
    return false;
}

bool HelloWorld::isDraw() const {
    return moveCount == 9;
}

void HelloWorld::nextTurn() {
    current = (current == Player::X) ? Player::O : Player::X;
}

void HelloWorld::resetGame() {
    std::fill(std::begin(board), std::end(board), Player::None);
    current = Player::X;
    moveCount = 0;
    inputLocked = false;
}

int HelloWorld::getCellAt(float x, float y) const {
    for (int i = 0; i < 9; i++)
        if (std::fabs(positions[i].x - x) < cellHalfSize &&
            std::fabs(positions[i].y - y) < cellHalfSize)
            return i;
    return -1;
}

void HelloWorld::onMouseDown(Event* event) {
    auto* e = static_cast<EventMouse*>(event);
    int cell = getCellAt(e->getCursorX(), e->getCursorY());

    if (!makeMove(cell)) return;

    drawSymbol(positions[cell], current);

    WinResult result{};
    if (checkWin(result)) {
        inputLocked = true;
        showWinLine(positions[result.start], positions[result.end]);
        showRestartButton();
        return;
    }
    if (isDraw()) {
        inputLocked = true;
        showDrawMessage();
        showRestartButton();
        return;
    }

    nextTurn();
}


void HelloWorld::drawSymbol(Vec2 pos, Player player) {
    const float s = 40.0f;
    const float thickness = 4.0f;
    if (player == Player::X) {
        Color4F blue(0.0f, 51 / 255.0f, 153 / 255.0f, 1.0f);
        drawNode->drawSegment({ pos.x - s, pos.y - s }, { pos.x + s, pos.y + s }, thickness, blue);
        drawNode->drawSegment({ pos.x + s, pos.y - s }, { pos.x - s, pos.y + s }, thickness, blue);
    }
    else {
        const Color4F bgColor(102 / 255.0f, 0.0f, 1.0f, 1.0f); 
        drawNode->drawSolidCircle(pos, s, 0, 50, Color4F::RED);
        drawNode->drawSolidCircle(pos, s - thickness, 0, 50, bgColor);
    }
}

void HelloWorld::drawGrid(float left, float bottom, float size, float step) {
    for (int i = 1; i < 3; i++) {
        drawNode->drawSegment({ left + i * step, bottom },
            { left + i * step, bottom + size }, 2, Color4F::WHITE);
        drawNode->drawSegment({ left, bottom + i * step },
            { left + size, bottom + i * step }, 2, Color4F::WHITE);
    }
}

void HelloWorld::showWinLine(Vec2 start, Vec2 end) {
    auto winNode = DrawNode::create();
    this->addChild(winNode, 10);
    Vec2 dir = (end - start);
    dir.normalize();

    float extend = cellHalfSize * 0.9f;
    Vec2 from = start - dir * extend;
    Vec2 to = end + dir * extend;

    auto draw = CallFunc::create([winNode, from, to]() {
        winNode->drawSegment(from, to, 5.0f, Color4F::BLACK);
        });
    this->runAction(Sequence::create(DelayTime::create(0.3f), draw, nullptr));
}

void HelloWorld::showDrawMessage() {
    auto vs = Director::getInstance()->getVisibleSize();
    auto label = Label::createWithSystemFont("Draw!", "Arial", 60);
    label->setPosition(vs / 2);
    label->setColor(Color3B::WHITE);
    this->addChild(label, 20);
}

void HelloWorld::showRestartButton() {
    auto vs = Director::getInstance()->getVisibleSize();
    auto btn = Label::createWithSystemFont("RESTART", "Arial", 36);
    btn->setPosition(vs.width / 2, 30);
    btn->setColor(Color3B::YELLOW);
    this->addChild(btn, 20);

    auto listener = EventListenerMouse::create();
    listener->onMouseDown = [this, btn](Event* e) {
        auto* em = static_cast<EventMouse*>(e);
        if (std::fabs(em->getCursorX() - btn->getPositionX()) < 100 &&
            std::fabs(em->getCursorY() - btn->getPositionY()) < 30)
            Director::getInstance()->replaceScene(HelloWorld::createScene());
        };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, btn);
}