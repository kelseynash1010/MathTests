#pragma once
#include <vector>
#include "raylib.cpp/raylib-cpp.hpp"

class Spawner
{
public:
	Spawner(Texture2D SpriteSheet, int SpriteColumns);
	virtual void Update(float delta);
	void Draw();
	void Spawn(Vector2 spawnPos);
	bool CheckPlayerCollision(Rectangle playerBounds);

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
	struct Instance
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
	std::vector<Instance> instances;
	float spawnTimer;
};
