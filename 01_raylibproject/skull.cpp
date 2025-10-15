#include "skull.h"
const int screenWidth = 800;
const int screenHeight = 449;
Skull::Skull(Texture2D SpriteSheet, Vector2 startPosition) 
	: Sprite(SpriteSheet), position(startPosition), currentFrame(0), timer(0.0f), frameTime(0.1f)
{
	
}

void Skull::Update(float delta)
{

}


void Skull::Draw()
{
	
	DrawTextureRec(Sprite, frameRec, position, WHITE);
	
}



bool Skull::CheckPlayerCollision(Rectangle playerBounds)
{
	return false;
}
