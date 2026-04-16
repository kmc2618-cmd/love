//  cc game.c libraylib.a -framework Cocoa -framework IOKit
//  ./a.out
#include "raylib.h"
#include <math.h>

int main(void)
{

    const float screenWidth = 800.0f;
    const float screenHeight = 600.0f;

    InitWindow(screenWidth, screenHeight, "love jump!");
    SetTargetFPS(60);

    const float radius = 40.0f;
    
    const float ground = screenHeight;

    // 基準値
    const float base_enemy_speed = 4.0f;
    const float base_gravity = 1.0f;
    const float base_jump_power = 28.0f;

    // 難易度上昇率
    float speed_up_rate = 1.0f;

    float y = ground - radius;
    float velocity_y = 0.0f;

    float enemy_x = screenWidth;

    bool game_over = false;

    while (!WindowShouldClose())
    {
        // speed_up_rate を元に各値を計算
        float enemy_speed = base_enemy_speed * speed_up_rate;
        float gravity = base_gravity * speed_up_rate;

        // 最高到達点をほぼ一定にする
        float jump_power = base_jump_power * sqrtf(speed_up_rate);

        // プレイヤー関連
        if (IsKeyPressed(KEY_SPACE) && y >= ground - radius)
        {
            velocity_y = -jump_power;
        }

        // 重力処理
        y += velocity_y;
        if (y < ground - radius)
        {
            velocity_y += gravity;
        }
        else
        {
            y = ground - radius;
            velocity_y = 0.0f;
        }

        // 敵関連
        enemy_x -= enemy_speed;
        if (enemy_x < -radius)
        {
            enemy_x = screenWidth;

            // 少しずつ難易度アップ
            speed_up_rate += (float)GetRandomValue(-25,50)*0.01;
        }

        // ヒット判定
        bool touched = CheckCollisionCircles(
            (Vector2){400, y}, radius,
            (Vector2){enemy_x, ground - radius}, radius
        );

        if (touched)
        {
            game_over = true;
            break;
        }

        BeginDrawing();
            ClearBackground(PINK);
            DrawCircle((int)enemy_x, (int)(ground - radius), radius, BLACK);
            DrawCircle(400, (int)y, radius, SKYBLUE);

            DrawText(TextFormat("speed_up_rate: %.2f", speed_up_rate), 20, 20, 20, DARKGRAY);
        EndDrawing();
    }

    if (game_over){
        BeginDrawing();
        DrawText(TextFormat("FinalSpeedUpRate: %.2f", speed_up_rate), 20, 50, 35, BLACK);
        EndDrawing();

        int close_wait_time = 5 + GetTime();
        while (!WindowShouldClose() && close_wait_time >= GetTime()){
        }
    }

    CloseWindow();
    return 0;
}