#include "Crazy.h"
const int screenWidth = 800;
const int screenHeight = 449;

Crazy::Crazy(Texture2D SpriteSheet) : Sprite(SpriteSheet), currentFrame(0), timer(0.0f), frameTime(0.1f), spawnTimer(0.0f), speed(150.0f)
{
	frameWidth = Sprite.width / 12;
	frameHeight = Sprite.height;
}

void Crazy::Update(float delta)
{
	timer += delta;
	spawnTimer += delta;
	if (timer >= frameTime)
	{
		timer = 0.0f;
		currentFrame = (currentFrame + 1) % 4;
	}
	if (spawnTimer >= 2.0f && crows.size() < 15)
	{
		Spawn({ (float)(screenWidth + rand() % 100), (float)(rand() % (screenHeight - frameHeight)) });
		spawnTimer = 0.0f;
	}
	for (auto& crow : crows)
	{
		if (crow.popping)
		{
			crow.popTimer += delta;
			if (crow.popTimer >= crow.popFrameTime)
			{
				crow.popTimer = 0.0f;
				crow.popFrame++;
			}
			crow.frameRec.x = (11 + crow.popFrame) * frameWidth;
			if (crow.popFrame >= 1)
			{
				crow.popping = false;
			}
			continue;
		}
		crow.currentFrame = currentFrame;
		crow.frameRec.x = crow.currentFrame * frameWidth;

		crow.position.y += sin(GetTime() + crow.position.x * 2.0f) * 20.0f * delta;
		crow.position.x -= speed * delta;
		

		if (crow.hurting)
		{

		}




	}
	/* @review [design] [perf] Like Apple, you can check for this as you update the above, just don't remove until later */
	crows.erase(std::remove_if(crows.begin(), crows.end(), [](const Crow& c)
		{
			return c.position.x + c.frameRec.width < 0;
		}), crows.end());
}

void Crazy::Draw()
{
	float xScale = 1.5f;
	float yScale = 1.5f;

	for (auto& crow : crows)
	{
		//DrawTextureRec(Sprite, { crow.frameRec.x ,0, (float)frameWidth, (float)frameHeight, }, crow.position, WHITE);
		DrawTexturePro(Sprite,
			{ crow.frameRec.x ,0, (float)frameWidth, (float)frameHeight, },
			{ crow.position.x ,crow.position.y, (float)frameWidth * xScale, (float)frameHeight * yScale },
			{ 0,0 },
			0,
			WHITE);	
	}
}

void Crazy::Spawn(Vector2 spawnPos)
{
	Crow crow;
	crow.position = spawnPos;
	crow.currentFrame = rand() % 4;
	crow.frameRec = { 0,0, (float)frameWidth, (float)frameHeight };
	crows.push_back(crow);
}

void Crazy::CheckBulletCollision(std::vector<Bullet>& bullets)
{
	for (auto& crow : crows)
	{
		if (!crow.active || crow.popping) continue;
		Rectangle crowRect = { crow.position.x, crow.position.y, (float)frameWidth * 2.0f, (float)frameHeight * 2.0f };
		for (auto& bullet : bullets)
		{
			if (bullet.active)
			{
				if (CheckCollisionCircleRec(bullet.position, bullet.radius, crowRect))
				{
					bullet.active = false;
					crow.health -= 1;
					
					if (crow.health -= 1)
					{
						crow.popping = false;
						crow.popTimer = 0.0f;
						crow.popFrame = 0;
						crow.active = true;
						
						continue;
					}
					if (crow.health <= 0)
					{
						score += 3;
						crow.popping = true;
						crow.popTimer = 0.0f;
						crow.popFrame = 0;
						crow.active = false;
						
						continue;
				    }
					
				}

			}
		}
<<<<<<< HEAD
	}  
=======
	}
	/* @review [design] [perf] Like before, you can check for this as you update the above, just don't remove until later */
>>>>>>> 3ac1976b8e68341294964c7ba67689d78bb798b7
	crows.erase(std::remove_if(crows.begin(), crows.end(), [](Crow& c) {return !c.popping && c.health <= 0;}), crows.end());
}

bool Crazy::CheckPlayerCollision(Rectangle playerBounds)
{
	for (auto& crow : crows)
	{
		Rectangle crowRect = { crow.position.x, crow.position.y, (float)frameWidth * 2.0f, (float)frameHeight * 2.0f };
		if (CheckCollisionRecs(playerBounds, crowRect))
		{
			return true;
		}
	}
	return false;
}
