#pragma once
#include<graphics.h>
#include<vector>

class Pictures
{
public:
	std::vector<IMAGE*> frame_list;	//帧列表数组
public:
	Pictures(LPCTSTR path, int num);
	~Pictures();
};
//声明全局外部变量指针，在Picture.cpp中定义
extern	Pictures* pic_player_left;
extern	Pictures* pic_player_right;
extern	Pictures* pic_enemy_left;
extern	Pictures* pic_enemy_right;