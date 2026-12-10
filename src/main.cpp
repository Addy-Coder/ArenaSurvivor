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

struct Player
{
    Vector2 position;
    float radius;
    float speed;
};

int main()
{
    int WIDTH = 1280;
    int HEIGHT = 720;
    InitWindow(WIDTH, HEIGHT, "Arena Survior");

    SetTargetFPS(60);

    GameState currentState = GameState::MENU;

    // Player Properties
    Player player;
    player.position = {640, 360};
    player.radius = 15.0f;
    player.speed = 300.0f;

    std::vector<Bullet> bullets;
    float fireCoolDown = 0.25f;
    float fireTimer = fireCoolDown;
    bool rapidFireActive = false;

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
        Vector2 aimDirection = {0, 0};

        if (currentState == GameState::PLAYING)
        {
            fireTimer += deltaTime;

            if (IsKeyPressed(KEY_R))
            {
                TraceLog(LOG_INFO, "R is detected, Current Value : %s", rapidFireActive ? "true" : "false");
                rapidFireActive = !rapidFireActive;
            }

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

            player.position.x += movement.x * player.speed * deltaTime;
            player.position.y += movement.y * player.speed * deltaTime;

            player.position.x = Clamp(player.position.x, player.radius, WIDTH - player.radius);
            player.position.y = Clamp(player.position.y, player.radius, HEIGHT - player.radius);

            Vector2 mousePosition = GetMousePosition();

            aimDirection = {
                mousePosition.x - player.position.x,
                mousePosition.y - player.position.y};

            if (Vector2Length(aimDirection) > 0)
            {
                aimDirection = Vector2Normalize(aimDirection);
            }

            bool shouldFire = rapidFireActive ? IsMouseButtonDown(MOUSE_BUTTON_LEFT) : IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

            if (shouldFire && fireTimer >= fireCoolDown)
            {
                Bullet bullet;

                bullet.position = player.position;
                bullet.direction = aimDirection;
                bullet.speed = 600.0f;

                bullets.push_back(bullet);

                fireTimer = 0.0f;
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
        }

        BeginDrawing();

        ClearBackground(Color{20, 20, 25, 255});

        DrawText("Arena Survivor", 20, 20, 30, RAYWHITE);

        DrawFPS(20, 90);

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

            DrawCircleV(player.position, player.radius, BLUE);

            Vector2 aimEnd = {
                player.position.x + aimDirection.x * 40,
                player.position.y + aimDirection.y * 40};

            DrawLineEx(player.position, aimEnd, 4.0f, YELLOW);

            for (const Bullet &bullet : bullets)
            {
                DrawCircleV(bullet.position, 5.0f, YELLOW);
            }

            DrawText(TextFormat("Bullet Vector : %d", bullets.size()), 1000, 650, 25, YELLOW);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}