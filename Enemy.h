#pragma once
#include "Animation.h"
#include "Player.h"
#include "Bullet.h"
#include "Screen.h"
class Enemy
{
public:
	Enemy();
	~Enemy();
	
	void Move(const Player& player);
	void Draw(int delta);
	void Hurt();
	bool CheckPlayerCollision(const Player& player);
	bool CheckBulletCollision(const Bullet& bullet);
	bool CheckAlive();

private:
	enum class SpawnEdge	//×´Ì¬Ã¶¾Ù±äÁ¿
	{
		Up = 0,
		Down,
		Left,
		Right
	};
private:
	const int SPEED = 2;
	const int FRAME_WIDTH = 80;
	const int FRAME_HEIGHT = 80;
	const int SHADOW_WIDTH = 50;
	
	IMAGE img_shadow;
	Animation* anim_left;
	Animation* anim_right;
	POINT position = { 0,0 };
	bool facing_is_left = false;
	bool alive = true;

};

