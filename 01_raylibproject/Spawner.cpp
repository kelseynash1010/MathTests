#include "Spawner.h"

const int screenWidth = 800;
const int screenHeight = 449;

Spawner::Spawner(Texture2D SpriteSheet, int SpriteColumns = 9) : Sprite(SpriteSheet), currentFrame(0), timer(0.0f), frameTime(0.1f), spawnTimer(0.0f)
{
	frameWidth = Sprite.width / SpriteColumns;
	frameHeight = Sprite.height;
}

void Spawner::Update(float delta)
{
	timer += delta;
	spawnTimer += delta;
	if (timer >= frameTime)
	{
		timer = 0.0f;
		currentFrame = (currentFrame + 1) % 4;
	}
	if (spawnTimer >= 10.0f && instances.size() < 1)
	{
		Spawn({ (float)(screenWidth + rand() % 100), (float)(rand() % (screenHeight - frameHeight)) });
		spawnTimer = 0.0f;
	}
	for (auto& instance : instances)
	{
		if (instance.popping)
		{
			instance.popTimer += delta;
			if (instance.popTimer >= instance.popFrameTime)
			{
				instance.popTimer = 0.0f;
				instance.popFrame++;
			}
			instance.frameRec.x = (5 + instance.popFrame) * frameWidth;
			if (instance.popFrame >= 4)
			{
				instance.popping = false;
			}
			continue;
		}
		instance.currentFrame = currentFrame;
		instance.frameRec.x = instance.currentFrame * frameWidth;

		instance.position.y += sin(GetTime() + instance.position.x * 2.0f) * 20.0f * delta;
		//instance.position.x -= speed * delta;
	}

	instances.erase(std::remove_if(instances.begin(), instances.end(), [](const Instance& a)
		{
			return a.position.x + a.frameRec.width < 0;
		}), instances.end());
}

void Spawner::Draw()
{
	for (auto& instance : instances)
	{
		DrawTextureRec(Sprite, { instance.frameRec.x ,0, (float)frameWidth, (float)frameHeight, }, instance.position, WHITE);
	}
}

void Spawner::Spawn(Vector2 spawnPos)
{
	Instance instance;
	instance.position = spawnPos;
	instance.currentFrame = rand() % 4;
	instance.frameRec = { 0,0, (float)frameWidth, (float)frameHeight };
	instances.push_back(instance);
}

bool Spawner::CheckPlayerCollision(Rectangle playerBounds)
{
	for (auto& instance : instances)
	{
		if (!instance.active || instance.popping) continue;
		Rectangle instanceRect = { instance.position.x, instance.position.y, (float)frameWidth, (float)frameHeight };

		if (CheckCollisionRecs(playerBounds, instanceRect))
		{
			instance.health -= 1;
			return true;

		}
		if (instance.health < 0)
		{
			instance.popping = true;
			instance.popTimer = 0.0f;
			instance.popFrame = 0;
			instance.active = false;

		}
	}
	/* @review [design] Does this need to happen here? Aren't we already doing this in Item::Update()? */
	instances.erase(std::remove_if(instances.begin(), instances.end(), [](Instance& a) {return !a.popping && a.health <= 0; }), instances.end());
	return false;
}
