#pragma once
#include "raylib.cpp/raylib-cpp.hpp"

/* @review [design] The "Player" type is not explicitly referenced here. Could move to .cpp if needed there. */
#include "Player.h"

class Crazy
{
public:
	Crazy(Texture2D SpriteSheet);
	void Update(float delta);
	void Draw();
	void Spawn(Vector2 spawnPos);
	void CheckBulletCollision(std::vector<Bullet>& bullets);
	bool CheckPlayerCollision(Rectangle playerBounds);
	float speed;
    int score = 0;
private:
	Texture2D Sprite;
	Rectangle frameRec;
	int frameWidth, frameHeight;
	int currentFrame;
	float timer;
	float frameTime;
	

	struct Crow
	{
		Vector2 position;
		int currentFrame;
		Rectangle frameRec;
		int health = 1;
       bool active = true;
	   

	   bool popping = false;
	   float popTimer = 0.0f;
	   float popFrameTime = 0.3f;
	   int popFrame = 0;
	};
	std::vector<Crow> crows;
	float spawnTimer;
};
