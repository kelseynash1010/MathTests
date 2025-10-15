#include "raylib.cpp/raylib-cpp.hpp"
const int screenWidth = 800;
const int screenHeight = 449;

struct Skull
{
	Texture2D Sprite;
	Vector2 position;
	int theFrame = 0;
	float theFrameTime = 0.0f;
	float theFrameSpeed = 0.2f;
	bool active = true;
	bool animating = false;
};


Rectangle GetRect() const
{
	return
	{
		position.x, position.y, 64, 64
	};
}

void startAnimation()
{
	animating = true;
	theFrame = 0;
	theFrameTime = 0;
}

void Update(float delta)
{
	if (animating)
	{
		theFrameTime += delta;
		if (theFrameTime >= theFrameSpeed)
		{
			theFrameTime = 0;
			theFrame++;
			if (theFrame > 12)
			{
				active = false;
			}
		}
	}
}


void Draw()
{
	if (!active) return;
	Rectangle src = { (float)(theFrame * 64),0 , 64, 64 };
	DrawTextureRec(Sprite, src, position, WHITE);	
}




