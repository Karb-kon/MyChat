#include "Player.h"
Player::Player()
{
	loadimage(&img_shadow, _T("img/shadow_player.png"));
	anim_left = new Animation(pic_player_left, 45);
	anim_right = new Animation(pic_player_right, 45);
}
Player::~Player()
{
	delete anim_left;
	delete anim_right;
}
void Player::ProcessEvent(const ExMessage& msg)		//键盘操控移动
{
	switch (msg.message)
	{
	case WM_KEYDOWN:
		switch (msg.vkcode)
		{
		case VK_UP:
			is_move_up = true;
			break;
		case VK_DOWN:
			is_move_down = true;
			break;
		case VK_LEFT:
			is_move_left = true;
			break;
		case VK_RIGHT:
			is_move_right = true;
			break;
		}
		break;

	case WM_KEYUP:
		switch (msg.vkcode)
		{
		case VK_UP:
			is_move_up = false;
			break;
		case VK_DOWN:
			is_move_down = false;
			break;
		case VK_LEFT:
			is_move_left = false;
			break;
		case VK_RIGHT:
			is_move_right = false;
			break;
		}
		break;
	}
}
void Player::Move()
{
		//向量归一化处理player坐标移动
	dir_x = is_move_right - is_move_left;
	dir_y = is_move_down - is_move_up;
	double len_dir = sqrt(dir_x * dir_x + dir_y * dir_y);	//浮点型过度，尽量保存精度
	if (len_dir != 0)
	{
		double normalized_x = dir_x / len_dir;
		double normalized_y = dir_y / len_dir;
		position.x += (int)(normalized_x * SPEED);
		position.y += (int)(normalized_y * SPEED);
	}
	//防止玩家出框
	if (position.x < 0)position.x = 0;
	if (position.y < 0)position.y = 0;
	if (position.x > screen.WINDOW_WIDTH - FRAME_WIDTH) position.x = screen.WINDOW_WIDTH - FRAME_WIDTH;
	if (position.y > screen.WINDOW_HEIGHT - FRAME_HEIGHT) position.y = screen.WINDOW_HEIGHT - FRAME_HEIGHT;
}
void Player::Draw(int delta)
{
	int shadow_pos_x = position.x + (FRAME_WIDTH / 2 - SHADOW_WIDTH / 2);	//阴影居中
	int shadow_pos_y = position.y + FRAME_HEIGHT - 10;						//阴影微微向上处于玩家身后
	putimage_alpha(shadow_pos_x, shadow_pos_y, &img_shadow);

	static bool facing_is_left = false;
	if (dir_x < 0)
		facing_is_left = true;
	else if (dir_x > 0)
		facing_is_left = false;
	if (facing_is_left)
		anim_left->Play(position.x, position.y, delta);
	else
		anim_right->Play(position.x, position.y, delta);
}
const POINT& Player::GetPosition() const
{
	return position;
}
