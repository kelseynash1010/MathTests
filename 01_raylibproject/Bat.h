#pragma once
#include "raylib.cpp/raylib-cpp.hpp"
#include "Player.h"
#include "matrix3.h"
#include "Vector2.h"
#include "Vector3.h"

class Bat
{
public:
	Bat(Texture2D SpriteSheet);
	void Update(float delta);
	void Draw();
	void Spawn(Vector2 spawnPos);
	void CheckBulletCollision(std::vector<Bullet>& bullets);
	bool CheckPlayerCollision(Rectangle playerBounds);
	int score = 0; /* @review [design] What is the meaning of score on a bat?*/

private:
	Texture2D Sprite;
	Rectangle frameRec;
	int frameWidth, frameHeight;
	int currentFrame;
	float timer;
	float frameTime;
	
	/* @review [design] Is this the same logic as an Apple? */
	struct Bot
	{
		Vector2 position;
		int currentFrame;
		Rectangle frameRec;
		int health = 3;
		bool active = true; 

		bool popping = false;
		float popTimer = 0.0f;
		float popFrameTime = 0.4f;
		int popFrame = 0;
	};
	std::vector<Bot> bots;
	float spawnTimer;
};

