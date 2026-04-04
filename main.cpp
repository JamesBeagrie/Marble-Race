#include "raylib.h"
#include "ball.h"
#include "object.h"
#include <math.h>
#include <iostream>
#include "mathlib.h"
#include "context.h"
#include "objectlib.h"
#include "windowlib.h"

bool setup(Context* context) {
    Ball ball({0.0f,0.0f}, {-10.0f,5.521f}, {10.0f,10.0f});
    createWaveBowl(context->gameContext.environment, {0.0f,0.0f}, 1000.0f, 200.0f, 300);
    context->gameContext.ball = ball;

    context->cameraFollowType = FollowType::ball_delayed;
    context->cameraPos = {0.0f,0.0f};

    context->state = State::main_menu;
    return true;
}

void update(Context* context) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        vec2 mousePos = reverseFormatWindowVec2(context, static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()));
        context->gameContext.ball.p = mousePos;
        context->gameContext.ball.v = {0.0f,0.0f};
    }               

    if (IsKeyDown(87)) {
        std::cout << "W" << std::endl;
        context->gameContext.ball.v += {0.0f,0.1f};
    }
    if (IsKeyDown(65)) {
        std::cout << "A" << std::endl;
        context->gameContext.ball.v += {-0.1f,0.0f};
    }
    if (IsKeyDown(83)) {
        std::cout << "S" << std::endl;
        context->gameContext.ball.v += {0.0f,-0.1f};
    }
    if (IsKeyDown(68)) {
        std::cout << "D" << std::endl;
        context->gameContext.ball.v += {0.1f,0.0f};
    }

    switch(context->cameraFollowType) {
        case FollowType::ball:
            context->cameraPos = context->gameContext.ball.p;
            break;
        case FollowType::ball_delayed:
            context->cameraPos = context->cameraPos + (context->gameContext.ball.p - context->cameraPos)/10.0f;
            break;
        default:
        context->cameraPos = {0.0f,0.0f};
    }
    
    for (auto& obj : context->gameContext.environment) {
        obj->update();
    }
    context->gameContext.ball.update(context->gameContext);
}

void draw(Context* context) {
    BeginDrawing();
    ClearBackground(BLACK);
    for (auto& obj : context->gameContext.environment) {
        obj->draw(context);
    }
    context->gameContext.ball.draw(context);
    gameScreenText();
    EndDrawing();
}

void drawMainScreen(Context* context) {
    BeginDrawing();
    ClearBackground(BLACK);
    mainScreenText();
    EndDrawing();
}

void updateMainScreen(Context* context) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        context->state = State::game;
    }
}

//
// Program entry point
//
// Sets up the game environment and player then runs in a loop of updating and drawing
//

int main(void)
{
    
    Context context;

    if (setup(&context)) {
        std::cout << "Setup complete!" << std::endl;
    }

    InitWindow(800, 600, "Ball Bounce");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        switch (context.state) {
            case State::main_menu:
                updateMainScreen(&context);
                drawMainScreen(&context);
                break;

            case State::game:
                update(&context);
                draw(&context);
                break;
            default:
            break;
        }
    }
    CloseWindow();
    return 0;
}