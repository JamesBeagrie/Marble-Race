#ifndef CONTEXT_H
#define CONTEXT_H

#include <vector>
#include "object.h"
#include "ball.h"
#include "mathlib.h"

enum class FollowType {
    ball,
    ball_delayed,
    mouse,
    none
};

enum class State {
    main_menu,
    game
};

class GameContext {
    public:
    std::vector<std::unique_ptr<Object>> environment;
    Ball ball;
    bool onGround;
};

class Context {
    public:
    FollowType cameraFollowType;
    vec2 cameraPos;

    State state;

    GameContext gameContext;
};

#endif