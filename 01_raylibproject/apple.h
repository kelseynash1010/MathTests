#pragma once
#include "raylib.cpp/raylib-cpp.hpp"

#include "Player.h"
class Item
{
public:
	Item(Texture2D SpriteSheet);
	void Update(float delta);
	void Draw();
	void Spawn(Vector2 spawnPos);
	bool CheckPlayerCollision(Rectangle playerBounds);
	float speed;
	
private:
	Texture2D Sprite;
	Rectangle frameRec;
	int frameWidth, frameHeight;
	int currentFrame;
	float timer;
	float frameTime;

	struct Apple
	{
		Vector2 position;
		int currentFrame;
		Rectangle frameRec;
		int health = 1;
		bool active = true;

		bool popping = false;
		float popTimer = 0.0f;
		float popFrameTime = 0.1f;
		int popFrame = 0;
	};
	std::vector<Apple> apples;
	float spawnTimer;
};