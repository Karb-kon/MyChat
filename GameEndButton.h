#pragma once
#include "Button.h"
class GameEndButton : public Button
{
public:
	GameEndButton(RECT rect, LPCTSTR path_img_idle, LPCTSTR path_img_holding, LPCTSTR path_img_pushed)
		:Button(rect, path_img_idle, path_img_holding, path_img_pushed) {
	}
	~GameEndButton() = default;
	bool Check()
	{
		return running;
	}

protected:
	void OnClick()
	{
		running = false;
	}
private:
	bool running = true;

};
