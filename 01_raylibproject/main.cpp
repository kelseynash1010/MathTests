/*
 * 
 * @review [style] Prefer to organize headers in the following order:
 * - system/compiler        (e.g., cmath)
 * - third party libraries  (e.g., raylib)
 * - your libraries         (e.g., Vector)
 * - your project           (e.g., Bat)
 */
#include <iostream>
#include "raylib.h"
#include "raylib.cpp/raylib-cpp.hpp"

#include <cmath>
#include "Player.h"
#include "Bat.h"
#include "Crazy.h"
#include "apple.h"
#include "Health.h"
#include "main.h"

/* @review [style] Prefer constants over macros */

#define MAX_FRAME_DELAY     20
#define MIN_FRAME_DELAY     1
enum GameState
{
    START_SCREEN,
    GAMEPLAY,
    END_SCREEN
};

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------

int playerHealth = 10;
int maxhealth = 10;
int minhealth = 0;
float damageCoolDown = 0.0f;
bool gameOver = true;
int score = 0;

int main(void)
{

    /* @review [style] prefer CamelCase for all identifiers except constants */

    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 449;
    int score = 0;
    /* @review [game] Customize title to suit your game */
    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");
    int animFrames = 0;

    Texture2D background = LoadTexture("background2.png");
    Texture2D playerTexture = LoadTexture("birdhurt.png");
    Texture2D batTexture = LoadTexture("bat3.png");
    Texture2D crowTexture = LoadTexture("crowdie1.png");
    Texture2D appleTexture = LoadTexture("finalapple.png");
    Texture2D healthdownTexture = LoadTexture("health.png");
    Texture2D healthupTexture = LoadTexture("healthup.png");
    Texture2D monsterTexture = LoadTexture("m2.png");

    Texture2D bg = LoadTexture("frame3.png");
    Texture2D btn = LoadTexture("darkbutton.png");
    Texture2D btnHover = LoadTexture("lightbutton.png");
    Texture2D ebg = LoadTexture("died.png");

    Texture2D turret = LoadTexture("turret.png");

    Player player(playerTexture, { 200,200 });
    Bat bot(batTexture);
    Crazy crow(crowTexture);
    Item apple(appleTexture);
   
    score = bot.score + crow.score;
 
    Rectangle buttonBounds = {
       screenWidth / 2 - btn.width / 2.0f,
       screenHeight / 2 + 50,
       (float)btn.width,
       (float)btn.height
    };
    GameState currentState = START_SCREEN;
    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())
    {
        BeginDrawing();
        float delta = GetFrameTime();
       
        ClearBackground(RAYWHITE);

        /* @review [style] fix inconsistent indentation below */

        switch (currentState)
        {
         case START_SCREEN:
         {
            DrawTexture(bg, 0, 0, WHITE);

            Vector2 mousePos = GetMousePosition();
            bool isHovering = CheckCollisionPointRec(mousePos, buttonBounds);

            if (isHovering)
            {
                DrawTexture(btnHover, buttonBounds.x, buttonBounds.y, WHITE);
            }
            else
            {
                DrawTexture(btn, buttonBounds.x, buttonBounds.y, WHITE);
            }

            if ((isHovering && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) || IsKeyPressed(KEY_ENTER))
            {
                currentState = GAMEPLAY;
            }
         } break;
         /* @review [style] does this "break" statement belong to the START_SCREEN case above? */

            case GAMEPLAY:
            {
            /* @review [logic] [design] no need to clear again here; you already cleared above */
            ClearBackground(RAYWHITE);
            DrawTexture(background, 0, 0, WHITE);
            DrawText("move the bird with arrow keys, Press space while moving to shoot", 10, 10, 20, DARKGRAY);

            /* @review [design] prefer UPDATE first, then draw */

            player.Draw();
            bot.Draw();
            crow.Draw();
            apple.Draw();


            DrawText(TextFormat("Health: %d", playerHealth), 10, 30, 20, RED);
            DrawText(TextFormat("Score: %d", bot.score + crow.score), 10, 50, 20, LIGHTGRAY);

            player.Update(delta);
            bot.Update(delta);
            crow.Update(delta);
            apple.Update(delta);
            

            bot.CheckBulletCollision(player.GetBullets());

            /* @review [logic] this "if statement" isn't doing anything. the following statement is ALWAYS running */
            if (damageCoolDown > 0.0f);
            damageCoolDown -= delta;

            crow.CheckBulletCollision(player.GetBullets());
            /* @review [logic] this "if statement" isn't doing anything. the following statement is ALWAYS running */
            if (damageCoolDown > 0.0f);
            damageCoolDown -= delta;

            apple.CheckPlayerCollision(player.GetBounds());
            /* @review [logic] this "if statement" isn't doing anything. the following statement is ALWAYS running */
            if (damageCoolDown > 0.0f);
            damageCoolDown -= delta;

            /* @review [design] item specific behavior could be defined in an "Apple" type instead of in main */
            if (damageCoolDown <= 0.0f && apple.CheckPlayerCollision(player.GetBounds()))
            {
                playerHealth++;
                /* @review [design] prefer variable over magic values that may change */
                /* @review [game] apples give you i-frames? */
                damageCoolDown = 5.0f;
            }
            if (damageCoolDown <= 0.0f && bot.CheckPlayerCollision(player.GetBounds()))
            {
                playerHealth--;
                /* @review [design] prefer variable over magic values that may change */
                damageCoolDown = 3.0f;
            }
            if (damageCoolDown <= 0.0f && crow.CheckPlayerCollision(player.GetBounds()))
            {
                playerHealth--;
                /* @review [design] prefer variable over magic values that may change */
                damageCoolDown = 2.0f;
            }
            if (playerHealth > maxhealth)
            {
                playerHealth = maxhealth;
            }
              if (playerHealth <= minhealth)
              {
                playerHealth = minhealth;
                
                /* @review [game] we have to press a key to progress to END SCREEN? */
               if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_SPACE))
                {
                    currentState = END_SCREEN;
                }
              }          
            } break;

            case END_SCREEN:
            {
                DrawTexture(ebg, 0, 0, WHITE);
                
            } break;


        }
        EndDrawing();
    }
        UnloadTexture(playerTexture);
        UnloadTexture(batTexture);
        UnloadTexture(crowTexture);
        UnloadTexture(appleTexture);
        UnloadTexture(background);
        //--------------------------------------------------------------------------------------
        CloseWindow();        // Close window and OpenGL context
        //--------------------------------------------------------------------------------------
        return 0;
}