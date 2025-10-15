#include "apple.h"
/* @review [design] recommend either querying raylib for screen size or storing it in a "globals" object */
const int screenWidth = 800;
const int screenHeight = 449;

Item::Item(Texture2D SpriteSheet) : Sprite(SpriteSheet), currentFrame(0), timer(0.0f), frameTime(0.1f), spawnTimer(0.0f), speed(130.0f)
{
	frameWidth = Sprite.width / 9;
	frameHeight = Sprite.height;
}

/* @review [style] indentation is unusual */

void Item::Update(float delta)
{
	timer += delta;
	spawnTimer += delta;
		if (timer >= frameTime)
		{
			timer = 0.0f;
			currentFrame = (currentFrame + 1) % 4;
		}
			if (spawnTimer >= 10.0f && apples.size() < 1)
			{
				Spawn({ (float)(screenWidth + rand() % 100), (float)(rand() % (screenHeight - frameHeight)) });
				spawnTimer = 0.0f;
			}
				for (auto& apple : apples)
				{
					if (apple.popping)
					{
						apple.popTimer += delta;
						if (apple.popTimer >= apple.popFrameTime)
						{
							apple.popTimer = 0.0f;
							apple.popFrame++;
						}
							apple.frameRec.x = (5 + apple.popFrame) * frameWidth;
							if (apple.popFrame >= 4)
							{
								apple.popping = false;
							}
							continue;
					}
							apple.currentFrame = currentFrame;
						apple.frameRec.x = apple.currentFrame * frameWidth;

					apple.position.y += sin(GetTime() + apple.position.x * 2.0f) * 20.0f * delta;
				apple.position.x -= speed * delta;
}
/* @review [design] [perf] You can check for this as you update the above, just don't remove until later */
apples.erase(std::remove_if(apples.begin(), apples.end(), [](const Apple& a)
	{
		return a.position.x + a.frameRec.width < 0;
	}), apples.end());
}

void Item::Draw()
{
	for (auto& apple : apples)
	{
		DrawTextureRec(Sprite, { apple.frameRec.x ,0, (float)frameWidth, (float)frameHeight, }, apple.position, WHITE);
	}
}

void Item::Spawn(Vector2 spawnPos)
{
	Apple apple;
	apple.position = spawnPos;
	apple.currentFrame = rand() % 4;
	apple.frameRec = { 0,0, (float)frameWidth, (float)frameHeight };
	apples.push_back(apple);
}

bool Item::CheckPlayerCollision(Rectangle playerBounds)
{
	for (auto& apple : apples)
	{
		if (!apple.active || apple.popping) continue;
		Rectangle appleRect = { apple.position.x, apple.position.y, (float)frameWidth, (float)frameHeight };
		
			if (CheckCollisionRecs(playerBounds, appleRect))
			{
				apple.health -= 1;
				return true;
				
			}
				if (apple.health < 0)
				{
					apple.popping = true;
					apple.popTimer = 0.0f;
					apple.popFrame = 0;
					apple.active = false;
					
				}
	}
	/* @review [design] Does this need to happen here? Aren't we already doing this in Item::Update()? */
apples.erase(std::remove_if(apples.begin(), apples.end(), [](Apple& a) {return !a.popping && a.health <= 0;}), apples.end());
return false;
}
