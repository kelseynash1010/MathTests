#pragma once
#include "raylib.cpp/raylib-cpp.hpp"

struct Bullet
{
	Vector2 position;
	Vector2 velocity;
	bool active = false;
	float radius = 2.0f;
	void Update(float delta);
	void Draw();

};
class Player
{
public: 
	Player(Texture2D SpriteSheet, Vector2 startPosition);
	void Update(float delta);
	void Draw();
	void Shoot();
	std::vector<Bullet>& GetBullets();
	Vector2 GetPosition() const;
	Rectangle GetBounds() const;
	

private:
	
	Texture2D Sprite;
	Rectangle frameRec;
	Vector2 position;
	int frameWidth, frameHeight;
	int currentFrame;
	int maxHearts = 10;
	int maxhealth = maxHearts;
	float frameTime, timer;
	float speed;
	float damageTimer = 0.0f;
	float damagetime = 0.3f;
	bool isDamaged;
	bool movingRight;

	std::vector<Bullet> bullets;
	
	struct turret
	{
		Vector2 position;
		int currentFrame;
		Rectangle frameRec;
		void Draw();
		void Update(float delta);
	};
};