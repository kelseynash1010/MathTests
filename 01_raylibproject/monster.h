#pragma once
#include "raylib.cpp/raylib-cpp.hpp"

#include "Player.h"

class Monster
{
public:
	Monster(Texture2D SpriteSheet);
	void Update(float delta);
	void Draw();
	void Spawn(Vector2 spawnPos);
	void CheckBulletCollision(std::vector<Bullet>& bullets);
	bool CheckPlayerCollision(Rectangle playerBounds);
	const int screenWidth = 800;
	float speed;
	int score = 0;
	float leftBound = 0;
	float rightBound = screenWidth - 50 - frameWidth;
private:
	Texture2D Sprite;
	Rectangle frameRec;
	int frameWidth, frameHeight;
	int currentFrame;
	float timer;
	float frameTime;
	


	struct Blob
	{
		Vector2 position;
		int currentFrame;
		Rectangle frameRec;
		int health = 5;
		bool active = true;
		bool movingRight = true;
		bool movingLeft = true;

		bool popping = false;
		float popTimer = 0.0f;
		float popFrameTime = 0.3f;
		int popFrame = 0;
	};
	std::vector<Blob>blobs;
	float spawnTimer;
};