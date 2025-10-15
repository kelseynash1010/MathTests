#pragma once
#include "raylib.cpp/raylib-cpp.hpp"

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
		int health = 12;
       bool active = true;
	   
	   bool hurting = false;
	   float hurtTimer = 0.0f;
	   float hurtFrameTime = 0.1f;
	   int hurtFrame = 0;

	   bool popping = false;
	   float popTimer = 0.0f;
	   float popFrameTime = 0.1f;
	   int popFrame = 0;
	};
	std::vector<Crow> crows;
	float spawnTimer;
};
