#pragma once
#include "Button.h"
#pragma comment(lib,"Winmm.lib")	//播放音乐前提条件
class GameStartButton : public Button
{
public:
	GameStartButton(RECT rect, LPCTSTR path_img_idle, LPCTSTR path_img_holding, LPCTSTR path_img_pushed) 
		:Button(rect, path_img_idle, path_img_holding, path_img_pushed) {}
	~GameStartButton() = default;
	bool Check()
	{
		return is_game_start;	
	}

protected:
	void OnClick()
	{
		is_game_start = true;
		mciSendString(_T("play bgm repeat from 0"), NULL, 0, NULL);	//循环播放bgm
	}
private:
	bool is_game_start = false;

};
