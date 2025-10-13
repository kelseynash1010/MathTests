#include "Health.h"

Hearts::Hearts(Texture2D SpriteSheet) : Sprite(SpriteSheet), currentFrame(0), timer(0.0f), frameTime(0.1f)
{
	frameWidth = Sprite.width / 11;
	frameHeight = Sprite.height;
}

void Hearts::Update(float delta)
{
	timer += delta;
	if (timer >= frameTime)
	{
		timer = 0.0f;
		currentFrame = (currentFrame + 1) % 4;
	}
}

void Hearts::Draw()
{
	for (auto& health : healths)
	{
		DrawTextureRec(Sprite, { health.frameRec.x ,0, (float)frameWidth, (float)frameHeight, }, health.position, WHITE);
	}
}
