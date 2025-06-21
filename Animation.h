#pragma once
#include<graphics.h>
#include<vector>
#include "Pictures.h"
class Animation
{
public:
	Animation(Pictures* pic, int interval);
	~Animation() = default;
	void Play(int x,int y,int delta);

private:
	int interval_ms;	//帧间隔(ms)
	int timer = 0;		//动画计时器
	int idx_frame = 0;	//动画帧索引
	Pictures* anim_pic;	//动画帧
};

#pragma comment(lib,"MSIMG32.LIB")
inline void putimage_alpha(int x, int y, IMAGE* img)
{
	int w = img->getwidth();
	int h = img->getheight();
	AlphaBlend(GetImageHDC(NULL), x, y, w, h, GetImageHDC(img), 0, 0, w, h, { AC_SRC_OVER,0,255,AC_SRC_ALPHA });
}//借助系统绘图函数实现透明通道混叠