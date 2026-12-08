#include <stddef.h>
#include <math.h>
#include "raylib.h"

#define WINDOW_WIDTH   800
#define WINDOW_HEIGHT  600
#define PADDLE_WIDTH   15
#define PADDLE_HEIGHT  100
#define BALL_SIZE      15
#define PADDLE_SPEED   450.0f
#define BALL_SPEED     400.0f
#define NET_LINE_WIDTH 4
#define NET_STEP       30

typedef struct {
    Vector2 pos;
    float   speed;
} Paddle;

typedef struct {
    Vector2 pos;
    Vector2 vel;
    float   speed;
} Ball;

int main(void)
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Pong - Raylib");
    SetTargetFPS(60);

    // Загрузка шрифта с кириллицей
    Font font = LoadFontEx("arial.ttf", 40, NULL, 0);

    // Игровые объекты
    Paddle leftPaddle  = { .pos = { 30, WINDOW_HEIGHT/2 - PADDLE_HEIGHT/2 }, .speed = PADDLE_SPEED };
    Paddle rightPaddle = { .pos = { WINDOW_WIDTH - 30 - PADDLE_WIDTH, WINDOW_HEIGHT/2 - PADDLE_HEIGHT/2 }, .speed = PADDLE_SPEED * 0.85f };
    Ball   ball        = { .pos = { WINDOW_WIDTH/2 - BALL_SIZE/2, WINDOW_HEIGHT/2 - BALL_SIZE/2 },
                           .vel = { 1, 1 }, .speed = BALL_SPEED };

    // AI параметры
    bool aiEnabled = true;       // AI активен
    float aiReaction = 0.12f;    // Коэффициент реакции (меньше = медленнее)
    int aiDifficulty = 3;        // 1 = легко, 2 = средне, 3 = сложно

    int scoreLeft  = 0;
    int scoreRight = 0;

    // Случайное начальное направление
    if (GetRandomValue(0, 1) == 0) ball.vel.x = -1;
    if (GetRandomValue(0, 1) == 0) ball.vel.y = -1;

    while (!WindowShouldClose())
    {
        // --- Управление ---
        if (IsKeyDown(KEY_W) && leftPaddle.pos.y > 0)
            leftPaddle.pos.y -= leftPaddle.speed * GetFrameTime();
        if (IsKeyDown(KEY_S) && leftPaddle.pos.y < WINDOW_HEIGHT - PADDLE_HEIGHT)
            leftPaddle.pos.y += leftPaddle.speed * GetFrameTime();

        // Переключение AI и сложности
        if (IsKeyPressed(KEY_A)) aiEnabled = !aiEnabled;
        if (IsKeyPressed(KEY_ONE)) { aiDifficulty = 1; }
        if (IsKeyPressed(KEY_TWO)) { aiDifficulty = 2; }
        if (IsKeyPressed(KEY_THREE)) { aiDifficulty = 3; }

        // --- AI управление правой ракеткой ---
        if (aiEnabled)
        {
            // Целевая позиция: центр ракетки должен следовать за мячом
            float targetY = ball.pos.y + BALL_SIZE/2.0f - PADDLE_HEIGHT/2.0f;

            // Ограничение скорости AI в зависимости от сложности
            float maxSpeed = PADDLE_SPEED;
            switch (aiDifficulty) {
                case 1: maxSpeed = PADDLE_SPEED * 0.6f; break;  // Легко
                case 2: maxSpeed = PADDLE_SPEED * 0.8f; break;  // Средне
                case 3: maxSpeed = PADDLE_SPEED * 1.0f; break;  // Сложно
            }

            // Плавное движение к цели с ограничением скорости
            float dy = targetY - rightPaddle.pos.y;
            if (fabsf(dy) > 1.0f) {
                float move = fminf(fabsf(dy) * aiReaction * 10.0f, maxSpeed * GetFrameTime());
                rightPaddle.pos.y += (dy > 0 ? move : -move);
            }

            // Ограничение в пределах экрана
            if (rightPaddle.pos.y < 0) rightPaddle.pos.y = 0;
            if (rightPaddle.pos.y > WINDOW_HEIGHT - PADDLE_HEIGHT) rightPaddle.pos.y = WINDOW_HEIGHT - PADDLE_HEIGHT;
        }
        else
        {
            // Ручное управление
            if (IsKeyDown(KEY_UP) && rightPaddle.pos.y > 0)
                rightPaddle.pos.y -= rightPaddle.speed * GetFrameTime();
            if (IsKeyDown(KEY_DOWN) && rightPaddle.pos.y < WINDOW_HEIGHT - PADDLE_HEIGHT)
                rightPaddle.pos.y += rightPaddle.speed * GetFrameTime();
        }

        // --- Физика мяча ---
        ball.pos.x += ball.vel.x * ball.speed * GetFrameTime();
        ball.pos.y += ball.vel.y * ball.speed * GetFrameTime();

        // Отскок от верха/низа
        if (ball.pos.y <= 0 || ball.pos.y >= WINDOW_HEIGHT - BALL_SIZE)
            ball.vel.y = -ball.vel.y;

        // Коллизия с левой ракеткой
        if (ball.pos.x <= leftPaddle.pos.x + PADDLE_WIDTH &&
            ball.pos.x >= leftPaddle.pos.x &&
            ball.pos.y + BALL_SIZE >= leftPaddle.pos.y &&
            ball.pos.y <= leftPaddle.pos.y + PADDLE_HEIGHT)
        {
            ball.vel.x = 1;
            float relativeY = (ball.pos.y + BALL_SIZE/2.0f) - (leftPaddle.pos.y + PADDLE_HEIGHT/2.0f);
            ball.vel.y = relativeY * 0.04f;
        }

        // Коллизия с правой ракеткой
        if (ball.pos.x + BALL_SIZE >= rightPaddle.pos.x &&
            ball.pos.x <= rightPaddle.pos.x + PADDLE_WIDTH &&
            ball.pos.y + BALL_SIZE >= rightPaddle.pos.y &&
            ball.pos.y <= rightPaddle.pos.y + PADDLE_HEIGHT)
        {
            ball.vel.x = -1;
            float relativeY = (ball.pos.y + BALL_SIZE/2.0f) - (rightPaddle.pos.y + PADDLE_HEIGHT/2.0f);
            ball.vel.y = relativeY * 0.04f;
        }

        // --- Счёт ---
        if (ball.pos.x < -BALL_SIZE)
        {
            scoreRight++;
            ball.pos = (Vector2){ WINDOW_WIDTH/2 - BALL_SIZE/2, WINDOW_HEIGHT/2 - BALL_SIZE/2 };
            ball.vel.x = (GetRandomValue(0,1) == 0 ? 1 : -1);
            ball.vel.y = (GetRandomValue(0,1) == 0 ? 1 : -1);
        }
        else if (ball.pos.x > WINDOW_WIDTH)
        {
            scoreLeft++;
            ball.pos = (Vector2){ WINDOW_WIDTH/2 - BALL_SIZE/2, WINDOW_HEIGHT/2 - BALL_SIZE/2 };
            ball.vel.x = (GetRandomValue(0,1) == 0 ? 1 : -1);
            ball.vel.y = (GetRandomValue(0,1) == 0 ? 1 : -1);
        }

        // --- Отрисовка ---
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Сетка
        for (int y = 0; y < WINDOW_HEIGHT; y += NET_STEP)
            DrawRectangle(WINDOW_WIDTH/2 - NET_LINE_WIDTH/2, y, NET_LINE_WIDTH, NET_STEP/2, GRAY);

        // Игровые объекты
        DrawRectangle(leftPaddle.pos.x, leftPaddle.pos.y, PADDLE_WIDTH, PADDLE_HEIGHT, DARKBLUE);
        DrawRectangle(rightPaddle.pos.x, rightPaddle.pos.y, PADDLE_WIDTH, PADDLE_HEIGHT, DARKBLUE);
        DrawCircle(ball.pos.x + BALL_SIZE/2, ball.pos.y + BALL_SIZE/2, BALL_SIZE/2, ORANGE);

        // Счёт
        DrawTextEx(font, TextFormat("%d", scoreLeft),  (Vector2){WINDOW_WIDTH/2 - 100, 30}, 40, 2, BLACK);
        DrawTextEx(font, TextFormat("%d", scoreRight), (Vector2){WINDOW_WIDTH/2 + 70, 30}, 40, 2, BLACK);

        // Подсказка
        const char *aiStatus = aiEnabled ? "AI (A - off)" : "Manual (A - on)";
        const char *diffText = aiDifficulty == 1 ? "Easy" : (aiDifficulty == 2 ? "Medium" : "Hard");
        DrawTextEx(font, TextFormat("W/S - left paddle   |    Down/Up - right paddle %s", aiStatus), (Vector2){200, WINDOW_HEIGHT - 55}, 14, 2, GRAY);
        DrawTextEx(font, TextFormat("Difficult: %s [1] [2] [3]", diffText), (Vector2){260, WINDOW_HEIGHT - 35}, 14, 2, GRAY);

        EndDrawing();
    }

    UnloadFont(font);
    CloseWindow();
    return 0;
}
