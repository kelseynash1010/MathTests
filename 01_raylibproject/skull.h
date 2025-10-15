#pragma once
#include "raylib.cpp/raylib-cpp.hpp"

#include "Player.h"

class Skull
{
public:
	
	Skull(Texture2D SpriteSheet, Vector2 startPosition);
	void Update(float delta);
	void Draw();
	
	bool CheckPlayerCollision(Rectangle playerBounds);
	

private:
	Texture2D Sprite;
	Rectangle frameRec;
	int frameWidth, frameHeight;
	int currentFrame;
	float timer;
	float frameTime;
	bool popping = false;
	float popTimer = 0.0f;
	float popFrameTime = 0.1f;
	int popFrame = 0;
	Vector2 position;
};
