#pragma once

#include "Player.h"

class Hearts
{
public:
	Hearts(Texture2D SpriteSheet);
	void Update(float delta);
	void Draw();

private:
	Texture2D Sprite;
	Rectangle frameRec;
	int frameWidth, frameHeight;
	int currentFrame;
	float timer;
	float frameTime;

	struct Health
	{
		Vector2 position;
		int currentFrame;
		Rectangle frameRec;
		bool active = true;

		bool popping = false;
		float popTimer = 0.0f;
		float popFrameTime = 0.3f;
		int popFrame = 0;
	};
	std::vector<Health> healths;
};