#pragma once
#include"Animation.h"
#include"Screen.h"

class Player
{
public:
	const int SPEED = 5;
	const int FRAME_WIDTH = 80;
	const int FRAME_HEIGHT = 80;
	const int SHADOW_WIDTH = 40;
public:
	Player();
	~Player();
	void ProcessEvent(const ExMessage& msg);
	void Move();
	void Draw(int delta);
	const POINT& GetPosition() const;

private:
	IMAGE img_shadow;
	Animation* anim_left;
	Animation* anim_right;
	POINT position = { (screen.WINDOW_WIDTH - FRAME_WIDTH) / 2,(screen.WINDOW_HEIGHT - FRAME_HEIGHT) / 2 };
	bool is_move_up = false;
	bool is_move_down = false;
	bool is_move_left = false;
	bool is_move_right = false;
	int dir_x = is_move_right - is_move_left;
	int dir_y = is_move_down - is_move_up;

};
