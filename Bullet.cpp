#include "Bullet.h"
void Bullet::Draw() const
{
	setlinecolor(RGB(135, 206, 250));
	setfillcolor(RGB(125, 106, 150));
	fillcircle(position.x, position.y, RADIUS);
}