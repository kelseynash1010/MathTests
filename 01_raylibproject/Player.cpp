#include "Player.h"
const int screenWidth = 800;
const int screenHeight = 449;

Player::Player(Texture2D SpriteSheet, Vector2 startPosition)
	: Sprite(SpriteSheet), position(startPosition), currentFrame(0), timer(0.0f), frameTime(0.1f), speed(150.0f), movingRight(true)
{
	frameWidth = Sprite.width / 3;
	frameHeight = Sprite.height;
	frameRec = { 0.0f,0.0f,(float)frameWidth,(float)frameHeight };
	bullets.resize(100);
}

void Player::Update(float delta)
{

	if (IsKeyPressed(KEY_SPACE)) Shoot();
	for (auto& bullet : bullets)
		bullet.Update(delta);
	timer += delta;
	if (isDamaged)
	{
		damageTimer += delta;
		if (damageTimer >= damagetime)
		{
			isDamaged = false;
			damageTimer = 0.0f;
		}
		
		frameRec.x = 2 * frameWidth;
	}
	else
	{
		
		if (timer >= frameTime)
		{
			timer = 0.0f;
			currentFrame = (currentFrame + 1) % 2;
		}

		frameRec.x = currentFrame * frameWidth;
	}

	frameRec.width = movingRight ? -(float)frameWidth : (float)frameWidth;
	if (IsKeyDown(KEY_RIGHT)) position.x += speed * delta, movingRight = true;
	if (IsKeyDown(KEY_LEFT)) position.x -= speed * delta, movingRight = false;
	if (IsKeyDown(KEY_UP)) position.y -= speed * delta;
	if (IsKeyDown(KEY_DOWN)) position.y += speed * delta;

	if (position.x < 0) position.x = 0;
	if (position.x + frameWidth > screenWidth) position.x = screenWidth - frameWidth;
	if (position.y < 0) position.y = 0;
	if (position.y + frameHeight > screenHeight) position.y = screenHeight - frameWidth;
	
	
}

void Player::Draw()
{
	DrawTextureRec(Sprite, frameRec, position, WHITE);
	for (auto& bullet : bullets)
		bullet.Draw();
}

void Player::Shoot()
{
	Vector2 dir = movingRight ? Vector2{ 1.0f, 0.0f } : Vector2{ -1.0f, 0.0f };

	for (auto& bullet : bullets)
	{
		if (!bullet.active)
		{
			bullet.position = {position.x + frameWidth / 2.0f, position.y + frameHeight / 2.0f};
			bullet.velocity = Vector2Scale(dir, 400);
			bullet.active = true;
			break;
		}
	}
}

std::vector<Bullet>& Player::GetBullets()
{
	return bullets;
}

Vector2 Player::GetPosition() const
{
	return position;
}

Rectangle Player::GetBounds() const
{
	return { position.x, position.y, (float)frameWidth,(float)frameHeight };
}

void Bullet::Update(float delta)
{
	if (!active) return;
	position.x += velocity.x * delta;
	position.y += velocity.y * delta;
	if (position.x < 0 || position.x > 800 || position.y < 0 || position.y > 449)
	active = false;
}

void Bullet::Draw()
{
	if (active)
	DrawCircleV(position, radius, YELLOW);
}

void Player::turret::Draw()
{

}

void Player::turret::Update(float delta)
{
}
