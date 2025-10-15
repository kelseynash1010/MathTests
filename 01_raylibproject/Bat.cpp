#include "Bat.h"
#include "Player.h"

Bat::Bat(Texture2D SpriteSheet) : Sprite(SpriteSheet),  currentFrame(0), timer(0.0f), frameTime(0.1f), spawnTimer(0.0f)
{
	frameWidth = Sprite.width / 5;
	frameHeight = Sprite.height;
}

void Bat::Update(float delta)
{
	timer += delta;
	spawnTimer += delta;
	if (timer >= frameTime)
	{
		timer = 0.0f;
		currentFrame = (currentFrame + 1) % 4;
	}
	if (spawnTimer >= 1.0f && bots.size() < 15)
	{
		/* @review [design] Recommend these spawn parameters are stored as variables, not as magic values in the code */
		Spawn({ (float)(rand() % 700 + 50), (float)(rand() % 300 + 50) });
		spawnTimer = 0.0f;
	}
	for (auto& bot : bots)
	{
		if (bot.popping)
		{
			bot.popTimer += delta;
			if (bot.popTimer >= bot.popFrameTime)
			{
				bot.popTimer = 0.0f;
				bot.popFrame++;
			}
			bot.frameRec.x = (4 + bot.popFrame) * frameWidth;
			if (bot.popFrame >= 1)
			{
				bot.popping = false;
			}
			continue;
		}
		bot.currentFrame = currentFrame;
		bot.frameRec.x = bot.currentFrame * frameWidth;
		bot.position.y += sin(GetTime() + bot.position.x * 2.0f) * 20.0f * delta;
	}
}

void Bat::Draw()
{
	for (auto& bot : bots)
	{
		DrawTextureRec(Sprite, { bot.frameRec.x ,0, (float)frameWidth, (float)frameHeight, }, bot.position, WHITE);
	}
}

void Bat::Spawn(Vector2 spawnPos)
{
	Bot bot;
	bot.position = spawnPos;
	bot.currentFrame = rand() % 4;
	bot.frameRec = { 0,0, (float)frameWidth, (float)frameHeight };
	bots.push_back(bot);
	
}

void Bat::CheckBulletCollision(std::vector<Bullet>& bullets)
{
	for (auto& bot : bots)
	{
		if (!bot.active || bot.popping) continue;
		Rectangle botRect = { bot.position.x, bot.position.y, (float)frameWidth, (float)frameHeight };
		for (auto& bullet : bullets)
		{
			if (bullet.active)
			{
				if (CheckCollisionCircleRec(bullet.position, bullet.radius, botRect))
				{
					bullet.active = false;
					bot.health -= 1;
					

					if (bot.health <= 0)
					{
                        score += 1;
						bot.popping = true;
						bot.popTimer = 0.0f;
						bot.popFrame = 0;
						bot.active = false;
					}
				}
			}
		}
	}

	bots.erase(std::remove_if(bots.begin(), bots.end(), [](Bot& b) {return !b.popping && b.health <= 0;}), bots.end());
}

bool Bat::CheckPlayerCollision(Rectangle playerBounds)
{
	for (auto& bot : bots)
	{
		Rectangle botRect = { bot.position.x, bot.position.y, (float)frameWidth, (float)frameHeight };
		if (CheckCollisionRecs(playerBounds, botRect))
		{
			return true;
		}
	}
	return false;
}
