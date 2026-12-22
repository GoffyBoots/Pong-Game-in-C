#include "raylib.h"
#include <math.h>

#define WIDTH     800
#define HEIGHT    450
#define PADDLE_W  12
#define PADDLE_H  80
#define BALL_R    8
#define WIN_SCORE 5

static Vector2 ball, speed;

/* Put the ball in the middle and send it left (-1) or right (+1) */
static void ResetBall(int direction)
{
    ball = (Vector2){ WIDTH / 2.0f, HEIGHT / 2.0f };
    speed.x = 300.0f * direction;
    speed.y = (float)GetRandomValue(-200, 200);
}

/* Bounce off a paddle: speed up, and aim by where the ball hit */
static void Bounce(Rectangle paddle, int direction)
{
    float offset = (ball.y - (paddle.y + PADDLE_H / 2.0f)) / (PADDLE_H / 2.0f);
    speed.x = fminf(fabsf(speed.x) * 1.08f, 700.0f) * direction;
    speed.y = offset * 300.0f;
}

int main(void)
{
    InitWindow(WIDTH, HEIGHT, "Pong");
    SetTargetFPS(60);

    Rectangle left  = { 30, (HEIGHT - PADDLE_H) / 2.0f, PADDLE_W, PADDLE_H };
    Rectangle right = { WIDTH - 30 - PADDLE_W, left.y, PADDLE_W, PADDLE_H };
    int leftScore = 0, rightScore = 0;
    ResetBall(1);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;   /* avoid big jumps if the window stalls */
        bool over = leftScore == WIN_SCORE || rightScore == WIN_SCORE;

        if (!over)
        {
            /* Input */
            if (IsKeyDown(KEY_W))    left.y  -= 400 * dt;
            if (IsKeyDown(KEY_S))    left.y  += 400 * dt;
            if (IsKeyDown(KEY_UP))   right.y -= 400 * dt;
            if (IsKeyDown(KEY_DOWN)) right.y += 400 * dt;

            /* Keep paddles on screen */
            left.y  = fmaxf(0, fminf(left.y,  HEIGHT - PADDLE_H));
            right.y = fmaxf(0, fminf(right.y, HEIGHT - PADDLE_H));

            /* Move the ball and bounce off top and bottom */
            ball.x += speed.x * dt;
            ball.y += speed.y * dt;
            if (ball.y < BALL_R)          { ball.y = BALL_R;          speed.y = fabsf(speed.y); }
            if (ball.y > HEIGHT - BALL_R) { ball.y = HEIGHT - BALL_R; speed.y = -fabsf(speed.y); }

            /* Paddle hits */
            if (speed.x < 0 && CheckCollisionCircleRec(ball, BALL_R, left))  Bounce(left, 1);
            if (speed.x > 0 && CheckCollisionCircleRec(ball, BALL_R, right)) Bounce(right, -1);

            /* Scoring */
            if (ball.x < 0)     { rightScore++; ResetBall(1); }
            if (ball.x > WIDTH) { leftScore++;  ResetBall(-1); }
        }
        else if (IsKeyPressed(KEY_SPACE))
        {
            leftScore = rightScore = 0;
            ResetBall(1);
        }

        BeginDrawing();
        ClearBackground(BLACK);
        DrawLine(WIDTH / 2, 0, WIDTH / 2, HEIGHT, GRAY);
        DrawRectangleRec(left, WHITE);
        DrawRectangleRec(right, WHITE);
        DrawCircleV(ball, BALL_R, YELLOW);
        DrawText(TextFormat("%d", leftScore),  WIDTH / 4,     20, 40, WHITE);
        DrawText(TextFormat("%d", rightScore), 3 * WIDTH / 4, 20, 40, WHITE);
        if (over)
        {
            const char *msg = leftScore == WIN_SCORE ? "Left player wins!" : "Right player wins!";
            DrawText(msg, (WIDTH - MeasureText(msg, 40)) / 2, 150, 40, GREEN);
            const char *again = "Press SPACE to play again";
            DrawText(again, (WIDTH - MeasureText(again, 20)) / 2, 270, 20, GRAY);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
