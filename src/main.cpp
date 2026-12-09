#include "raylib.h"
#include "raymath.h"
#include <vector>

struct Bullet
{
    Vector2 position;
    Vector2 direction;
    float speed;
};

int main()
{
    int WIDTH = 1280;
    int HEIGHT = 720;
    InitWindow(WIDTH, HEIGHT, "Arena Survior");

    SetTargetFPS(60);

    // Player Properties
    Vector2 playerPosition = {640, 360};
    float playerRadius = 15.0f;
    float playerSpeed = 300.0f;

    std::vector<Bullet> bullets;

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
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

        for (Bullet &bullet : bullets)
        {
            bullet.position.x += bullet.direction.x * bullet.speed * deltaTime;
            bullet.position.y += bullet.direction.y * bullet.speed * deltaTime;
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

        EndDrawing();
    }

    CloseWindow();

    return 0;
}