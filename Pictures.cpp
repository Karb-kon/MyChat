#include "Pictures.h"
Pictures::Pictures(LPCTSTR path, int num)	//（素材路径，画片数量）
{
	TCHAR path_flie[255];	//存储格式化后的文件路径
	for (size_t i = 0; i < num; i++)
	{
		_stprintf_s(path_flie, path, i);	//格式化路径（如"frame%d.png" -> "frame0.png"）

		IMAGE* frame = new IMAGE();
		loadimage(frame, path_flie);
		frame_list.push_back(frame);
	}
}
Pictures::~Pictures()
{
	for (size_t i = 0; i < frame_list.size(); i++)
		delete frame_list[i];
}
Pictures* pic_player_left;
Pictures* pic_player_right;
Pictures* pic_enemy_left;
Pictures* pic_enemy_right;
