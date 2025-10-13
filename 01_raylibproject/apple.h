#pragma once
#include "raylib.cpp/raylib-cpp.hpp"

#include "Player.h"

/* @review [style] mismatch between filename and class declaration */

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

	/* @review [design] Do all Items contain their own vector of Apples?
	 *
	 * Does this duplicate behavior that we're already defining above in Item?
	 */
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