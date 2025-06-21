#include "Button.h"

Button::Button(RECT rect,LPCTSTR path_img_idle, LPCTSTR path_img_holding, LPCTSTR path_img_pushed)
{
	region = rect;
	loadimage(&img_idle, path_img_idle);
	loadimage(&img_holding, path_img_holding);
	loadimage(&img_pushed, path_img_pushed);
}
bool Button::CheckCursurPos(int x, int y)
{
	return x > region.left && x<region.right && y>region.top && y < region.bottom;
}
void Button::ProcessEvent(const ExMessage& msg)
{
	switch (msg.message)
	{
	case WM_MOUSEMOVE:
		if (status == Status::Idle && CheckCursurPos(msg.x, msg.y))
			status = Status::Holding;
		else if (!CheckCursurPos(msg.x, msg.y))
			status = Status::Idle;
		break;
	case WM_LBUTTONDOWN:
		if (CheckCursurPos(msg.x, msg.y))
			status = Status::Pushed;
		break;
	case WM_LBUTTONUP:
		if (status == Status::Pushed)
			OnClick();
		break;
	default:
		break;
	};
}
void Button::Draw()
{
	switch (status)
	{
	case Status::Idle:
		putimage(region.left,region.top,&img_idle);
		break;
	case Status::Holding:
		putimage(region.left, region.top, &img_holding);
		break;
	case Status::Pushed:
		putimage(region.left, region.top, &img_pushed);
		break;
	default:
		break;
	}
}