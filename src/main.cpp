#include "raylib.h"
#include "raymath.h"
#include <vector>

struct Bullet
{
    Vector2 position;
    Vector2 direction;
    float speed;
    float damage;
};

enum class GameState
{
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER
};

struct WaveManager
{
    int currentWave;
    int enemiesToSpawn;
    int enemiesSpawned;
    float spawnInterval;
    float spawnTimer;
    int score;
    float survivalTime;
    bool isWaveCompleted;
    float interWaveDelay;
    float interWaveTimer;
    float enemyHealthMultiplier;
    float enemySpeedMultiplier;
};

struct Player
{
    Vector2 position;
    float radius;
    float speed;
    float health;
};

enum class EnemyType
{
    BASIC,
    FAST,
    TANK
};

struct Enemy
{
    Vector2 position;
    EnemyType enemyType;
    float radius;
    float speed;
    float health;
    float damage;
};

Vector2 GetRamdomSpawnPositions(int width, int height)
{
    int edge = GetRandomValue(0, 3);

    switch (edge)
    {
    case 0:
        return {(float)GetRandomValue(0, width), -20.0f};
    case 1:
        return {(float)GetRandomValue(0, width), height + 20.0f};
    case 2:
        return {-20.0f, (float)GetRandomValue(0, height)};
    case 3:
    default:
        return {width + 20.0f, (float)GetRandomValue(0, height)};
    }
}

bool IsSpawnPositionValid(Vector2 position, const std::vector<Enemy> &enemies)
{
    for (const Enemy &enemy : enemies)
    {
        float distance = Vector2Distance(position, enemy.position);
        if (distance < 60.0f)
        {
            return false;
        }
    }
    return true;
}

bool TryGetValidSpawnPosition(int width, int height, const std::vector<Enemy> &enemies, Vector2 &result)
{
    const int maxAttempts = 20;
    for (int i = 0; i < maxAttempts; i++)
    {
        Vector2 candidate = GetRamdomSpawnPositions(width, height);
        if (IsSpawnPositionValid(candidate, enemies))
        {
            result = candidate;
            return true;
        }
    }

    return false;
}

Enemy CreateEnemy(EnemyType enemyType, Vector2 position, float healthMultiplier, float speedMultiplier)
{
    Enemy enemy;
    enemy.position = position;
    enemy.enemyType = enemyType;

    switch (enemyType)
    {
    case EnemyType::FAST:
        enemy.radius = 12.0f;
        enemy.health = 50.0f;
        enemy.speed = 180.0f;
        enemy.damage = 10.0f;
        enemy.health *= healthMultiplier;
        enemy.speed *= speedMultiplier;
        return enemy;
    case EnemyType::TANK:
        enemy.radius = 22.0f;
        enemy.health = 250.0f;
        enemy.speed = 55.0f;
        enemy.damage = 10.0f;
        enemy.health *= healthMultiplier;
        enemy.speed *= speedMultiplier;
        return enemy;
    case EnemyType::BASIC:
    default:
        enemy.radius = 15.0f;
        enemy.damage = 10.0f;
        enemy.health = 100.0f;
        enemy.speed = 100.0f;
        enemy.health *= healthMultiplier;
        enemy.speed *= speedMultiplier;
        return enemy;
    }
}

EnemyType GetEnemyType(int index, int currentWave)
{
    if (currentWave >= 2 && index % 3 == 1)
    {
        return EnemyType::TANK;
    }

    if (index % 2 == 0)
    {
        return EnemyType::FAST;
    }

    return EnemyType::BASIC;
}

bool IsBulletCollidingWithEnemy(const Bullet &bullet, const Enemy &enemy)
{
    const int bulletRadius = 5.0f;

    float distance = Vector2Distance(bullet.position, enemy.position);

    return distance <= bulletRadius + enemy.radius;
}

bool IsEnemyCollidingWithPlayer(const Enemy &enemy, const Player &player)
{
    float distance = Vector2Distance(enemy.position, player.position);

    return distance <= player.radius + enemy.radius;
}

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
    player.health = 100.0f;

    std::vector<Bullet> bullets;
    float fireCoolDown = 0.25f;
    float fireTimer = fireCoolDown;
    bool rapidFireActive = false;
    float invulnerabilityDuration = 1.0f;
    float invulnerabilityTimer = 0.0;

    std::vector<Enemy> enemies;

    const int maxEnemies = 20;

    WaveManager waveManager;
    waveManager.currentWave = 1;
    waveManager.enemiesToSpawn = 10 + (waveManager.currentWave - 1) * 5;
    waveManager.enemiesSpawned = 0;
    waveManager.spawnInterval = 2.0f;
    waveManager.spawnTimer = 0.0f;
    waveManager.score = 0;
    waveManager.survivalTime = 0.0f;
    waveManager.isWaveCompleted = false;
    waveManager.interWaveDelay = 3.0f;
    waveManager.interWaveTimer = 0.0f;
    waveManager.enemyHealthMultiplier = 1.0f;
    waveManager.enemySpeedMultiplier = 1.0f;

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        if (currentState == GameState::PLAYING && player.health <= 0)
        {
            currentState = GameState::GAME_OVER;
        }

        if (currentState == GameState::GAME_OVER && IsKeyPressed(KEY_ENTER))
        {
            player.position = {640, 360};
            player.health = 100.0f;
            bullets.clear();
            enemies.clear();
            waveManager.currentWave = 1;
            waveManager.enemiesToSpawn = 10;
            waveManager.enemiesSpawned = 0;
            waveManager.spawnTimer = 0.0f;
            waveManager.interWaveTimer = 0.0f;
            waveManager.isWaveCompleted = false;
            waveManager.survivalTime = 0.0f;
            fireTimer = fireCoolDown;
            rapidFireActive = false;
            invulnerabilityTimer = 0.0f;
            currentState = GameState::PLAYING;
        }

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
        // if (currentState == GameState::PLAYING && IsKeyPressed(KEY_G))
        // {
        //     currentState = GameState::GAME_OVER;
        // }
        Vector2 movement = {0, 0};
        Vector2 aimDirection = {0, 0};

        if (currentState == GameState::PLAYING)
        {
            fireTimer += deltaTime;
            waveManager.spawnTimer += deltaTime;
            waveManager.survivalTime += deltaTime;

            if (invulnerabilityTimer > 0.0f)
            {
                invulnerabilityTimer -= deltaTime;
            }

            if (waveManager.spawnTimer > waveManager.spawnInterval && enemies.size() < maxEnemies && waveManager.enemiesToSpawn > 0)
            {
                Vector2 spawnPosition;

                if (TryGetValidSpawnPosition(WIDTH, HEIGHT, enemies, spawnPosition))
                {
                    EnemyType type = GetEnemyType(enemies.size(), waveManager.currentWave);

                    Enemy enemy = CreateEnemy(type, spawnPosition, waveManager.enemyHealthMultiplier, waveManager.enemySpeedMultiplier);

                    enemies.push_back(enemy);
                    waveManager.enemiesSpawned++;
                    waveManager.enemiesToSpawn--;

                    TraceLog(LOG_INFO, "    : x=%0.1f, y=%0.1f | Type:%d | Health:%.1f | Speed:%.1f >> Total Enemies : %d",
                             enemy.position.x,
                             enemy.position.y,
                             static_cast<int>(enemy.enemyType),
                             enemy.health,
                             enemy.speed,
                             enemies.size());
                }

                waveManager.spawnTimer = 0.0f;
            }

            if (waveManager.enemiesToSpawn == 0 && enemies.empty() && !waveManager.isWaveCompleted)
            {
                waveManager.isWaveCompleted = true;
                TraceLog(LOG_INFO, "Wave %d Completed !!", waveManager.currentWave);
            }

            if (waveManager.isWaveCompleted)
            {
                waveManager.interWaveTimer += deltaTime;
            }

            if (waveManager.isWaveCompleted && waveManager.interWaveTimer >= waveManager.interWaveDelay)
            {
                waveManager.currentWave++;

                waveManager.enemyHealthMultiplier = 1.0f + (waveManager.currentWave - 1) * 0.10f;

                waveManager.enemySpeedMultiplier = 1.0f + (waveManager.currentWave - 1) * 0.05f;

                waveManager.enemiesToSpawn = 10;
                waveManager.enemiesSpawned = 0;

                waveManager.spawnTimer = 0.0f;
                waveManager.interWaveTimer = 0.0f;
                waveManager.isWaveCompleted = false;

                TraceLog(LOG_INFO, "Starting Wave %d", waveManager.currentWave);
            }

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

            if (player.health > 0)
            {
                for (auto it = enemies.begin(); it != enemies.end(); ++it)
                {
                    Enemy &enemy = *it;
                    if (invulnerabilityTimer <= 0.0 &&
                        IsEnemyCollidingWithPlayer(enemy, player))
                    {
                        player.health -= enemy.damage;
                        invulnerabilityTimer = invulnerabilityDuration;
                        TraceLog(LOG_INFO, "Player has been hit, current health %.1f", player.health);
                    }
                }
            }
            for (auto it = enemies.begin(); it != enemies.end();)
            {
                Enemy &enemy = *it;

                if (enemy.health <= 0)
                {
                    if (enemy.enemyType == EnemyType::BASIC)
                    {
                        waveManager.score += 10;
                    }
                    else if (enemy.enemyType == EnemyType::FAST)
                    {
                        waveManager.score += 15;
                    }
                    else if (enemy.enemyType == EnemyType::TANK)
                    {
                        waveManager.score += 30;
                    }
                    it = enemies.erase(it);
                }
                else
                {
                    Vector2 direction = Vector2Normalize(player.position - enemy.position);

                    enemy.position.x += direction.x * enemy.speed * deltaTime;
                    enemy.position.y += direction.y * enemy.speed * deltaTime;

                    ++it;
                }
            }

            // if (!enemies.empty())
            // {
            //     TraceLog(LOG_INFO, "Enemy Moving at : x=%0.1f, y=%0.1f", enemies[0].position.x, enemies[0].position.y);
            // }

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
                bullet.damage = 25.0f;

                bullets.push_back(bullet);

                fireTimer = 0.0f;
            }

            for (auto it = bullets.begin(); it != bullets.end();)
            {
                Bullet &bullet = *it;

                bullet.position.x += bullet.direction.x * bullet.speed * deltaTime;
                bullet.position.y += bullet.direction.y * bullet.speed * deltaTime;

                bool bulletHit = false;

                for (Enemy &enemy : enemies)
                {
                    if (enemy.health > 0 && IsBulletCollidingWithEnemy(bullet, enemy))
                    {
                        enemy.health -= bullet.damage;
                        TraceLog(LOG_INFO, "Bullet collision with an enemy !!, health : %0.1f", enemy.health);
                        bulletHit = true;
                        break;
                    }
                }

                if (bulletHit ||
                    bullet.position.x < 0 ||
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

            DrawText(TextFormat("Health: %.0f", player.health), 20, 120, 20, WHITE);

            DrawCircleV(player.position, player.radius, BLUE);

            Vector2 aimEnd = {
                player.position.x + aimDirection.x * 40,
                player.position.y + aimDirection.y * 40};

            DrawLineEx(player.position, aimEnd, 4.0f, YELLOW);

            for (const Bullet &bullet : bullets)
            {
                DrawCircleV(bullet.position, 5.0f, YELLOW);
            }

            for (const Enemy &enemy : enemies)
            {
                DrawCircleV(enemy.position, enemy.radius, RED);
            }

            DrawText(TextFormat("Bullet Vector : %d", bullets.size()), 1000, 650, 25, YELLOW);

            DrawText(TextFormat("Survival Time: %.1f", waveManager.survivalTime), 20, 150, 20, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}