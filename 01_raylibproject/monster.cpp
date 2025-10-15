#include "monster.h"

// example change

const int screenWidth = 800;
const int screenHeight = 449;

Monster::Monster(Texture2D SpriteSheet) : Sprite(SpriteSheet), currentFrame(0), timer(0.0f), frameTime(0.1f), spawnTimer(0.0f), speed(110.0f)
{
	frameWidth = Sprite.width / 5;
	frameHeight = Sprite.height;
}

void Monster::Update(float delta)
{
	timer += delta;
	spawnTimer += delta;
	if (timer >= frameTime)
	{
		timer = 0.0f;
		currentFrame = (currentFrame + 1) % 4;
	}
	if (spawnTimer >= 5.0f && blobs.size() < 3)
	{
		Spawn({ -frameWidth - (float)(rand() % 100), (float)(rand() % (screenHeight - frameHeight)) });
		spawnTimer = 0.0f;
	}
	for (auto& blob : blobs)
	{
		if (blob.popping)
		{
			blob.popTimer += delta;
			if (blob.popTimer >= blob.popFrameTime)
			{
				blob.popTimer = 0.0f;
				blob.popFrame++;
			}
			blob.frameRec.x = (4 + blob.popFrame) * frameWidth;
			if (blob.popFrame >= 1)
			{
				blob.popping = false;
			}
			continue;
		}
		blob.currentFrame = currentFrame;

		blob.frameRec.x = blob.currentFrame * frameWidth;
		
		blob.position.y -= sin(GetTime() + blob.position.x * 2.0f) * 20.0f * delta;
		if (blob.movingRight)
		{		
			 blob.position.x += speed * delta;
		 if (blob.position.x >= rightBound)
		 {
			
			 blob.position.x = rightBound;
			 blob.movingRight = false;
			 
		 }
		}
		else
		{           
			blob.position.x -= speed * delta;
			if (blob.position.x <= leftBound)
			{
				blob.position.x = leftBound;
				blob.movingRight = true;
			}
		}	
	}
	blobs.erase(std::remove_if(blobs.begin(), blobs.end(), [](const Blob& b)
		{
			return !b.popping && b.health <= 0;
		}), blobs.end());
}

void Monster::Draw()
{
	for (auto& blob : blobs)
	{
		DrawTextureRec(Sprite, { blob.frameRec.x ,0, (float)frameWidth, (float)frameHeight, }, blob.position, WHITE);
	}
}

void Monster::Spawn(Vector2 spawnPos)
{
	Blob blob;
	blob.position = spawnPos;
	blob.currentFrame = rand() % 4;
	blob.frameRec = { 0,0, (float)frameWidth, (float)frameHeight };
	blobs.push_back(blob);
}

void Monster::CheckBulletCollision(std::vector<Bullet>& bullets)
{
	for (auto& blob : blobs)
	{
		if (!blob.active || blob.popping) continue;
		Rectangle blobRect = { blob.position.x, blob.position.y, (float)frameWidth, (float)frameHeight };
		for (auto& bullet : bullets)
		{
			if (bullet.active)
			{
				if (CheckCollisionCircleRec(bullet.position, bullet.radius, blobRect))
				{
					bullet.active = false;
					blob.health -= 1;
					
					if (blob.health <= 0)
					{
						score += 5;
						blob.popping = true;
						blob.popTimer = 0.0f;
						blob.popFrame = 0;
						blob.active = false;

					}
				}

			}
		}
	}

	blobs.erase(std::remove_if(blobs.begin(), blobs.end(), [](Blob& b) {return !b.popping && b.health <= 0;}), blobs.end());
}

bool Monster::CheckPlayerCollision(Rectangle playerBounds)
{
	for (auto& blob : blobs)
	{
		Rectangle blobRect = { blob.position.x, blob.position.y, (float)frameWidth, (float)frameHeight };
		if (CheckCollisionRecs(playerBounds, blobRect))
		{
			return true;
		}
	}

	return false;
}
