#include "Enemy.h"
Enemy::Enemy()
{
	loadimage(&img_shadow, _T("img/shadow_enemy.png"));
	anim_left = new Animation(pic_enemy_left, 45);
	anim_right = new Animation(pic_enemy_right, 45);

	SpawnEdge edge = (SpawnEdge)(rand() % 4);
	switch (edge)
	{
	case SpawnEdge::Up:
		position.x = rand() % screen.WINDOW_WIDTH;
		position.y = -FRAME_HEIGHT;
		break;
	case SpawnEdge::Down:
		position.x = rand() % screen.WINDOW_WIDTH;
		position.y = screen.WINDOW_HEIGHT;
		break;
	case SpawnEdge::Left:
		position.x = -FRAME_WIDTH;
		position.y = rand() % screen.WINDOW_HEIGHT;
		break;
	case SpawnEdge::Right:
		position.x = screen.WINDOW_WIDTH;
		position.y = rand() % screen.WINDOW_HEIGHT;
		break;
	default:
		break;
	}
}
Enemy::~Enemy()
{
	delete anim_left;
	delete anim_right;
}
void Enemy::Move(const Player& player)	//类似Player类的Move，以玩家为移动目标
{
	const POINT& player_position = player.GetPosition();
	int dir_x = player_position.x - position.x;
	int dir_y = player_position.y - position.y;
	double len_dir = sqrt(dir_x * dir_x + dir_y * dir_y);
	if (len_dir != 0)
	{
		double normalized_x = dir_x / len_dir;
		double normalized_y = dir_y / len_dir;
		position.x += (int)(normalized_x * SPEED);
		position.y += (int)(normalized_y * SPEED);
	}
	if (dir_x < 0)
		facing_is_left = true;
	else if (dir_x > 0)
		facing_is_left = false;
}
void Enemy::Draw(int delta)
{
	int shadow_pos_x = position.x + (FRAME_WIDTH / 2 - SHADOW_WIDTH / 2);
	int shadow_pos_y = position.y + FRAME_HEIGHT - 30;
	putimage_alpha(shadow_pos_x, shadow_pos_y, &img_shadow);
	
	if (facing_is_left)
		anim_left->Play(position.x, position.y, delta);
	else
		anim_right->Play(position.x, position.y, delta);
}
void Enemy::Hurt()
{
	alive = false;
}
bool Enemy::CheckPlayerCollision(const Player& player)
{
	POINT enemy_position = { position.x + FRAME_WIDTH / 2, position.y + FRAME_HEIGHT / 2 };
	bool enemy_in_x = player.GetPosition().x <= enemy_position.x && player.GetPosition().x + player.FRAME_WIDTH >= enemy_position.x;
	bool enemy_in_y = player.GetPosition().y <= enemy_position.y && player.GetPosition().y + player.FRAME_HEIGHT >= enemy_position.y;
	return enemy_in_x && enemy_in_y;
}
bool Enemy::CheckBulletCollision(const Bullet& bullet)
{
	bool bullet_in_x = position.x <= bullet.position.x && position.x + FRAME_WIDTH >= bullet.position.x;
	bool bullet_in_y = position.y <= bullet.position.y && position.y + FRAME_HEIGHT >= bullet.position.y;
	return bullet_in_x && bullet_in_y ;
}
bool Enemy::CheckAlive()
{
	return alive;
}
