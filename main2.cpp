#include "raylib.h"
#include <vector>
#include <cmath>
using namespace std;

struct Triangle {
    float x;
    float y;
    float width;
    float height;
    bool collide;
};

struct Ball {
    int posx;
    int posy;
    float size; // square size
    float speed;
    float jump;
    float gravity;
    float velocityY;
    bool onGround;
};

// Rectangle struct
struct reectangle {
    float posx;
    float posy;
    float width;
    float height;
};

float levelTime = 0.0f; // how long the level has been running
float maxLevelTime = 90.0f; // level lasts 90 seconds
bool gameOver = false;

struct CubeObstacle {
    Vector2 pos; // CENTER
    float size;
};

// Helper rectangle functions
Rectangle GetBallRect(const Ball& ball) {
    return { (float)ball.posx - ball.size / 2.0f, (float)ball.posy - ball.size / 2.0f, ball.size, ball.size };
}

Rectangle GetCubeRect(const CubeObstacle& cube) {
    return { cube.pos.x - cube.size / 2.0f, cube.pos.y - cube.size / 2.0f, cube.size, cube.size };
}

struct Spike {
    Vector2 pos; // BASE CENTER (on ground)
    float width;
    float height;
}s;

// Spike hitbox helper
// Spike hitbox helper (shorter deadly tip)
Rectangle GetSpikeRect(const Spike& spike) {
    float tipHeight = spike.height * 0.25f; // only bottom 25% is deadly
    return { spike.pos.x - spike.width / 2.0f, spike.pos.y - tipHeight, spike.width, tipHeight };
}


int main() {
    const int screenwidth = 1600;
    const int screenheight = 900;
    InitWindow(screenwidth, screenheight, "Geometry Dash");

    //====AUDIOS====
    InitAudioDevice();

    // Death sound
    Wave DeathSound = LoadWave("C:\\Users\\yeetb\\Documents\\Raylib\\deathgeometry.wav");
    Sound DeathSoundd = LoadSoundFromWave(DeathSound);
    SetMasterVolume(1.0f);
    UnloadWave(DeathSound);

    // Background music
    Music BGMusic = LoadMusicStream("C:\\Users\\yeetb\\Documents\\Raylib\\BackGroundMusic.wav");
    BGMusic.looping = true;
    PlayMusicStream(BGMusic);

    // Loaded textures
    Texture2D bg = LoadTexture("C:\\Users\\yeetb\\Documents\\Raylib\\BackGround.PNG");
    Texture2D spikeTex = LoadTexture("C:\\Users\\yeetb\\Documents\\Raylib\\spike1.PNG");
    Texture2D ballTex = LoadTexture("C:\\Users\\yeetb\\Documents\\Raylib\\ball[square]style 2.PNG");
    Texture2D cubeTex = LoadTexture("C:\\Users\\yeetb\\Documents\\Raylib\\block1.PNG");

    SetTextureFilter(cubeTex, TEXTURE_FILTER_POINT);
    SetTextureFilter(bg, TEXTURE_FILTER_POINT);

    SetTargetFPS(60);

    // Ground rectangle
    reectangle rec;
    rec.posx = 0;
    rec.height = 450;
    rec.posy = (float)screenheight - rec.height;
    rec.width = (float)screenwidth * 12; // extended ground

    // Ball
    Ball ball;
    ball.posx = screenwidth / 4;
    ball.posy = (int)(rec.posy - 40);
    ball.size = 80;
    ball.speed = 550;
    ball.jump = 1350;
    ball.gravity = 4100;
    ball.velocityY = 0;
    ball.onGround = true;

    // Triangle
    Triangle triangle;
    triangle.x = (float)screenwidth / 1.2f;
    triangle.y = (float)screenheight - rec.height;
    triangle.width = 80;
    triangle.height = 80;
    triangle.collide = true;

     vector<Spike> spikes;

// Original spikes
spikes.push_back({ {1800.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {2600.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {3000.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {4000.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {4200.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {4500.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {5200.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {6100.0f, rec.posy}, 80.0f, 80.0f });


// New manually placed spikes (normal difficulty)
spikes.push_back({ {7000.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {7500.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {8200.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {9000.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {9700.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {10500.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {11500.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {12500.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {13500.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {14500.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {15500.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {16500.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {17500.0f, rec.posy}, 80.0f, 80.0f });
spikes.push_back({ {18500.0f, rec.posy}, 80.0f, 80.0f });


// EXTENDING CUBES
vector<CubeObstacle> cubes;

// Original cubes
cubes.push_back({ {2000.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {3600.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {4100.0f, rec.posy - 120.0f}, 80.0f });
cubes.push_back({ {4900.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {6000.0f, rec.posy - 40.0f}, 80.0f });


// Stacked cubes (2-high)
cubes.push_back({ {2400.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {2400.0f, rec.posy - 120.0f}, 80.0f });
cubes.push_back({ {5300.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {5300.0f, rec.posy - 120.0f}, 80.0f });

// Stacked cubes (3-high)
cubes.push_back({ {2800.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {2800.0f, rec.posy - 120.0f}, 80.0f });
cubes.push_back({ {2800.0f, rec.posy - 200.0f}, 80.0f });
cubes.push_back({ {4100.0f, rec.posy - 120.0f}, 80.0f });

// New manually placed cubes (floor)
cubes.push_back({ {7000.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {7800.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {8600.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {9500.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {10400.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {11300.0f, rec.posy - 40.0f}, 80.0f });

// Stacked cubes (2-high)
cubes.push_back({ {8900.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {8900.0f, rec.posy - 120.0f}, 80.0f });
cubes.push_back({ {12000.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {12000.0f, rec.posy - 120.0f}, 80.0f });

// Stacked cubes (3-high)
cubes.push_back({ {10000.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {10000.0f, rec.posy - 120.0f}, 80.0f });
cubes.push_back({ {10000.0f, rec.posy - 200.0f}, 80.0f });
cubes.push_back({ {13500.0f, rec.posy - 40.0f}, 80.0f });
cubes.push_back({ {13500.0f, rec.posy - 120.0f}, 80.0f });
cubes.push_back({ {13500.0f, rec.posy - 200.0f}, 80.0f });

// Floating cubes (mild challenge)
cubes.push_back({ {15000.0f, rec.posy - 200.0f}, 80.0f });
cubes.push_back({ {15500.0f, rec.posy - 200.0f}, 80.0f });
cubes.push_back({ {16000.0f, rec.posy - 200.0f}, 80.0f });
cubes.push_back({ {16500.0f, rec.posy - 200.0f}, 80.0f });
cubes.push_back({ {17000.0f, rec.posy - 200.0f}, 80.0f });
cubes.push_back({ {17500.0f, rec.posy - 200.0f}, 80.0f });

// End-level cube
cubes.push_back({ {19000.0f, rec.posy - 40.0f}, 80.0f });


           
    // Camera
    Camera2D camera = { 0 };
    camera.target = {(float)ball.posx, (float)ball.posy};
    camera.offset = {screenwidth / 4.0f, screenheight / 2.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    float rotation = 0.0f;

    while (!WindowShouldClose()) {
        UpdateMusicStream(BGMusic);
        float deltaTime = GetFrameTime();

        // rotation logic
        if (!ball.onGround) {
            rotation += 360.0f * deltaTime;
        } else {
            rotation = round(rotation / 90.0f) * 90.0f;
        }

        if (!gameOver) {
            levelTime += deltaTime;
        }

        // 1. Event handling / Gravity
        if (!gameOver) {
            ball.posx += (int)(ball.speed * deltaTime);
            if (IsKeyDown(KEY_SPACE) && ball.onGround) {
                ball.velocityY = -ball.jump;
                ball.onGround = false;
            }
            ball.velocityY += ball.gravity * deltaTime;
            ball.posy += (int)(ball.velocityY * deltaTime);
        }

        // 2. Collisions
        if (ball.posy < 0) ball.posy = 0;

        float ballBottom = (float)ball.posy + ball.size / 2.0f;
        if (ballBottom >= rec.posy) {
            ball.posy = (int)(rec.posy - ball.size / 2.0f);
            ball.velocityY = 0;
            ball.onGround = true;
        } else {
            ball.onGround = false;
        }

        Rectangle ballRect = GetBallRect(ball);

        // Collision with cubes
        for (const auto& cube : cubes) {
    Rectangle cubeRect = GetCubeRect(cube);
    if (!CheckCollisionRecs(ballRect, cubeRect)) continue;

    float tolerance = 15.0f;
    bool collidedTop = false;

    if (ball.velocityY >= 0 && (ballRect.y + ballRect.height) <= (cubeRect.y + tolerance)) {
        // landing on top
        ball.posy = (int)(cubeRect.y - ball.size / 2.0f);
        ball.velocityY = 0;
        ball.onGround = true;
        collidedTop = true;
    } 
    else if ((ballRect.x + ballRect.width / 2) < cubeRect.x) {
        // left side collision
        ball.posx = cubeRect.x - ball.size / 2.0f;
        ball.velocityY = 0;
    } 
    else if ((ballRect.x + ballRect.width / 2) > cubeRect.x + cubeRect.width) {
        // right side collision
        ball.posx = cubeRect.x + cubeRect.width + ball.size / 2.0f;
        ball.velocityY = 0;
    }

    // Only respawn if hit sides or bottom, not top
    if (!collidedTop) {
        ball.posx = screenwidth / 4;
        ball.posy = (int)(rec.posy - ball.size / 2.0f);
        ball.velocityY = 0;
        ball.onGround = true;
        PlaySound(DeathSoundd);
        StopMusicStream(BGMusic);
        PlayMusicStream(BGMusic);
    }
}

        // Spike collision
        for (const auto& spike : spikes) {
            if (CheckCollisionRecs(ballRect, GetSpikeRect(spike))) {
                ball.posx = screenwidth / 4;
                ball.posy = (int)(rec.posy - ball.size / 2.0f);
                ball.velocityY = 0;
                ball.onGround = true;
                PlaySound(DeathSoundd);
                StopMusicStream(BGMusic);
                PlayMusicStream(BGMusic);
            }
        }

        // Update camera
        camera.target = {(float)ball.posx, (float)ball.posy};

        // 3. Drawing
        BeginDrawing();
        ClearBackground(DARKPURPLE);
        BeginMode2D(camera);

       // background tiling 
	   float scale = (float)screenheight / bg.height; 
	   float bgWidth = bg.width * scale;
	    for (float x = ball.posx - 1000; x < ball.posx + 2000; x += bgWidth)
		 { DrawTexturePro(bg, {0, 0, (float)bg.width, (float)bg.height}, {x, 0, bgWidth, (float)screenheight}, {0, 0}, 0.0f, WHITE); }



        // Draw cubes
        for (const auto& cube : cubes) {
            DrawTexturePro(cubeTex, {0, 0, (float)cubeTex.width, (float)cubeTex.height},
                           {cube.pos.x, cube.pos.y, cube.size, cube.size}, {cube.size / 2.0f, cube.size / 2.0f}, 0.0f, WHITE);
        }

        // Draw spikes
        for (const auto& spike : spikes) {
            DrawTexturePro(spikeTex, {0, 0, (float)spikeTex.width, (float)spikeTex.height},
                           {spike.pos.x - spike.width / 2.0f, spike.pos.y - spike.height, spike.width, spike.height},
                           {0, 0}, 0.0f, WHITE);
        }

        // Draw ball
        DrawTexturePro(ballTex, {0, 0, (float)ballTex.width, (float)ballTex.height},
                       {(float)ball.posx, (float)ball.posy, ball.size, ball.size},
                       {ball.size / 2.0f, ball.size / 2.0f}, rotation, WHITE);
       //LEVEL COMPLTE
       if (ball.posx>=rec.width) {
    DrawText(
        "LEVEL COMPLETE",
        camera.target.x - 200,
        camera.target.y - 100,
        50,
        GREEN
    );
    gameOver= true;
   }

        // Draw ground
        DrawRectangle((int)rec.posx, (int)rec.posy, (int)rec.width, (int)rec.height, DARKPURPLE);
        EndMode2D();
        EndDrawing();
    
}
    // Unload resources
    UnloadTexture(bg);
    UnloadTexture(spikeTex);
    UnloadTexture(ballTex);
    UnloadTexture(cubeTex);
    UnloadSound(DeathSoundd);
    UnloadMusicStream(BGMusic);

    CloseAudioDevice();
    CloseWindow();

    return 0;
    
}


