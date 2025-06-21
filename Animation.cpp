#include "Animation.h"

Animation::Animation(Pictures* pic, int interval)	
{
	interval_ms = interval;
	anim_pic = pic;
}

void Animation::Play(int x, int y, int delta)
{
	timer += delta;
	if (timer >= interval_ms)
	{
		idx_frame = (idx_frame + 1) % anim_pic->frame_list.size();
		timer = 0;		
	}

	putimage_alpha(x, y, anim_pic->frame_list[idx_frame]);

}
