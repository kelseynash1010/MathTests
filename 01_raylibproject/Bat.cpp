#include "Bat.h"
#include "Player.h"
#include "Vector2.h"
#include "Vector3.h"
#include "Matrix3.h"

using namespace MathClasses;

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
		Spawn(Vector2{ static_cast<float>(rand() % 700 + 50), static_cast<float>(rand() % 300 + 50) });
		spawnTimer = 0.0f;
	}
	Vector2 center{ 400.0f, 300.0f };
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
		Vector2 relPos = bot.position - center;
		Vector3 relPos3(relPos.x, relPos.y, 1.0f);
		float rotationSpeed = 1.0f; 
		Matrix3 rot = Matrix3::MakeRotateZ(rotationSpeed * delta);
		Vector3 newPos3 = rot * relPos3;
		bot.position = center + Vector2
		{ 
			newPos3.x, newPos3.y 
		};
	}
}


void Bat::Draw()
{
	for (auto& bot : bots)
	{
		::Vector2 drawPos = {bot.position.x, bot.position.y};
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
