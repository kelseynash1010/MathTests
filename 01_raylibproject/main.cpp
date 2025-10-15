#include "raylib.h"
#include "raylib.cpp/raylib-cpp.hpp"

#include <cmath>
#include "Player.h"
#include "Bat.h"
#include "monster.h"
#include "Crazy.h"
#include "apple.h"
#include "Health.h"
#include "main.h"
#include "skull.h"
#define MAX_FRAME_DELAY     20
#define MIN_FRAME_DELAY     1
enum GameState
{
    START_SCREEN,
    GAMEPLAY,
    END_SCREEN,
    EVIL_SCREEN
};

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------

int playerHealth = 10;
int maxhealth = 10;
int minhealth = 0;
float damageCoolDown = 0.0f;
bool gameOver = true;
int playerScore;
int maxScore = 5;
 int score = 0;
int main(void)
{

    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 449;
   
    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");
    int animFrames = 0;

    Texture2D background = LoadTexture("background2.png");
    Texture2D playerTexture = LoadTexture("birdhurt.png");
    Texture2D batTexture = LoadTexture("bat3.png");
    Texture2D crowTexture = LoadTexture("crowred.png");
    Texture2D appleTexture = LoadTexture("finalapple.png");
    Texture2D healthdownTexture = LoadTexture("health.png");
    Texture2D healthupTexture = LoadTexture("healthup.png");
    Texture2D blobTexture = LoadTexture("m3.png");

    Texture2D bg = LoadTexture("frame3.png");
    Texture2D btn = LoadTexture("darkbutton.png");
    Texture2D btnHover = LoadTexture("lightbutton.png");
    Texture2D ebg = LoadTexture("died.png");

    Texture2D gift = LoadTexture("skullbox.png");
    Rectangle buttonBounds1 = {
      screenWidth / 2 - gift.width / 2.0f,
      screenHeight / 2 + 50,
      (float)gift.width,
      (float)gift.height
    };
    Texture2D turret = LoadTexture("turret.png");

    Player player(playerTexture, { 200,200 });
    Bat bot(batTexture);
    Crazy crow(crowTexture);
    Monster blob(blobTexture);
    Item apple(appleTexture);
    Skull skull(gift, {300,300});
   
    playerScore = bot.score + crow.score + blob.score;
   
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

            case GAMEPLAY:
            {
            ClearBackground(RAYWHITE);
            DrawTexture(background, 0, 0, WHITE);
            DrawText("move the bird with arrow keys, Press space while moving to shoot", 10, 10, 20, DARKGRAY);

            player.Draw();
            blob.Draw();
            bot.Draw();
            crow.Draw();
            apple.Draw();


            DrawText(TextFormat("Health: %d", playerHealth), 10, 30, 20, RED);
            DrawText(TextFormat("Score: %d", bot.score + crow.score + blob.score), 10, 50, 20, LIGHTGRAY);

            player.Update(delta);
            bot.Update(delta);
            crow.Update(delta);
            apple.Update(delta);
            blob.Update(delta);

            blob.CheckBulletCollision(player.GetBullets());
            if (damageCoolDown > 0.0f)
            damageCoolDown -= delta;

            bot.CheckBulletCollision(player.GetBullets());
            if (damageCoolDown > 0.0f)
            damageCoolDown -= delta;

            crow.CheckBulletCollision(player.GetBullets());
            if (damageCoolDown > 0.0f)
            damageCoolDown -= delta;

            apple.CheckPlayerCollision(player.GetBounds());
            if (damageCoolDown > 0.0f)
            damageCoolDown -= delta;

            if (damageCoolDown <= 0.0f && apple.CheckPlayerCollision(player.GetBounds()))
            {
                
                playerHealth++;
                damageCoolDown = 5.0f;
            }
            if (damageCoolDown <= 0.0f && bot.CheckPlayerCollision(player.GetBounds()))
            {

                playerHealth--;
                damageCoolDown = 3.0f;
            }

            if (damageCoolDown <= 0.0f && blob.CheckPlayerCollision(player.GetBounds()))
            {

                playerHealth--;
                damageCoolDown = 3.0f;
            }
            if (damageCoolDown <= 0.0f && crow.CheckPlayerCollision(player.GetBounds()))
            {
                playerHealth--;
                damageCoolDown = 2.0f;
            }
            if (playerHealth > maxhealth)
            {
                playerHealth = maxhealth;
            }
           
             if (bot.score + crow.score + blob.score >= maxScore)
             {
                
                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_SPACE))
                {
                    currentState = EVIL_SCREEN;
                }
             }
               if (playerHealth <= minhealth)
               {
                  playerHealth = minhealth;
                
                  if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_SPACE))
                  {
                    currentState = END_SCREEN;
                  }
               }          
            } break;

            case EVIL_SCREEN:
            {
                DrawTexture(background, 0, 0, WHITE);
                DrawText(TextFormat("Here is a gift, Click on it to open..."), 140, 300, 30, RED);
                skull.Draw();

                
            }break;


            case END_SCREEN:
            {
                DrawTexture(ebg, 0, 0, WHITE);
                DrawText(TextFormat("Final Score: %d", bot.score + crow.score + blob.score), 290, 300, 30, GREEN);
            } break;


        }
        EndDrawing();
    }
        UnloadTexture(playerTexture);
        UnloadTexture(batTexture);
        UnloadTexture(blobTexture);
        UnloadTexture(crowTexture);
        UnloadTexture(appleTexture);
        UnloadTexture(background);
        //--------------------------------------------------------------------------------------
        CloseWindow();        // Close window and OpenGL context
        //--------------------------------------------------------------------------------------
        return 0;
}