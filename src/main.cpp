#include "raylib.h"
#include "raymath.h"
#include <vector>

struct Bullet
{
    Vector2 position;
    Vector2 direction;
    float speed;
};

enum class GameState
{
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER
};

int main()
{
    int WIDTH = 1280;
    int HEIGHT = 720;
    InitWindow(WIDTH, HEIGHT, "Arena Survior");

    SetTargetFPS(60);

    GameState currentState = GameState::MENU;

    // Player Properties
    Vector2 playerPosition = {640, 360};
    float playerRadius = 15.0f;
    float playerSpeed = 300.0f;

    std::vector<Bullet> bullets;

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        if (currentState == GameState::MENU && IsKeyPressed(KEY_ENTER))
        {
            currentState = GameState::PLAYING;
        }

        if (currentState == GameState::PLAYING && IsKeyPressed(KEY_P))
        {
            currentState = GameState::PAUSED;
        }

        else if (currentState == GameState::PAUSED && IsKeyPressed(KEY_P))
        {
            currentState = GameState::PLAYING;
        }
        if (currentState == GameState::PLAYING && IsKeyPressed(KEY_G))
        {
            currentState = GameState::GAME_OVER;
        }
        Vector2 movement = {0, 0};

        if (IsKeyDown(KEY_W))
        {
            movement.y -= 1;
        }

        if (IsKeyDown(KEY_S))
        {
            movement.y += 1;
        }

        if (IsKeyDown(KEY_A))
        {
            movement.x -= 1;
        }

        if (IsKeyDown(KEY_D))
        {
            movement.x += 1;
        }

        if (Vector2Length(movement) > 0)
        {
            movement = Vector2Normalize(movement);
        }

        playerPosition.x += movement.x * playerSpeed * deltaTime;
        playerPosition.y += movement.y * playerSpeed * deltaTime;

        playerPosition.x = Clamp(playerPosition.x, playerRadius, WIDTH - playerRadius);
        playerPosition.y = Clamp(playerPosition.y, playerRadius, HEIGHT - playerRadius);

        Vector2 mousePosition = GetMousePosition();

        Vector2 aimDirection = {
            mousePosition.x - playerPosition.x,
            mousePosition.y - playerPosition.y};

        if (Vector2Length(aimDirection) > 0)
        {
            aimDirection = Vector2Normalize(aimDirection);
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Bullet bullet;

            bullet.position = playerPosition;
            bullet.direction = aimDirection;
            bullet.speed = 600.0f;

            bullets.push_back(bullet);
        }

        for (auto it = bullets.begin(); it != bullets.end();)
        {
            Bullet &bullet = *it;

            bullet.position.x += bullet.direction.x * bullet.speed * deltaTime;
            bullet.position.y += bullet.direction.y * bullet.speed * deltaTime;

            if (bullet.position.x < 0 ||
                bullet.position.x > WIDTH ||
                bullet.position.y < 0 ||
                bullet.position.y > HEIGHT)
            {
                it = bullets.erase(it);
            }
            else
            {
                ++it;
            }
        }

        BeginDrawing();

        ClearBackground(Color{20, 20, 25, 255});

        DrawText("Arena Survivor", 20, 20, 30, RAYWHITE);

        DrawText(
            currentState == GameState::MENU ? "MENU" : currentState == GameState::PLAYING ? "PLAYING"
                                                   : currentState == GameState::PAUSED    ? "PAUSED"
                                                                                          : "GAME OVER",
            20, 60, 20, GREEN);

        if (currentState == GameState::MENU)
        {
            DrawText("Press ENTER to Start", WIDTH / 2 - 140,
                     HEIGHT / 2, 25, RAYWHITE);
        }

        if (currentState == GameState::PAUSED)
        {
            DrawText("PAUSED", WIDTH / 2 - 70, HEIGHT / 2, 40, YELLOW);
            DrawText("Press P to resume", WIDTH / 2 - 80, HEIGHT / 2 + 50, 20, RAYWHITE);
        }

        if (currentState == GameState::GAME_OVER)
        {
            DrawText("GAME OVER", WIDTH / 2 - 120,
                     HEIGHT / 2, 40, RED);

            DrawText("Your run has ended", WIDTH / 2 - 110,
                     HEIGHT / 2 + 50, 20, RAYWHITE);
        }

        if (currentState == GameState::PLAYING)
        {

            DrawCircleV(playerPosition, playerRadius, BLUE);

            Vector2 aimEnd = {
                playerPosition.x + aimDirection.x * 40,
                playerPosition.y + aimDirection.y * 40};

            DrawLineEx(playerPosition, aimEnd, 4.0f, YELLOW);

            for (const Bullet &bullet : bullets)
            {
                DrawCircleV(bullet.position, 5.0f, YELLOW);
            }

            // DrawText(TextFormat("x : %.2f", playerPosition.x), 1100, 650, 25, YELLOW);
            // DrawText(TextFormat("y : %.2f", playerPosition.y), 1100, 680, 25, YELLOW);
            DrawText(TextFormat("Bullet Vector : %d", bullets.size()), 1000, 650, 25, YELLOW);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}