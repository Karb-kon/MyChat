#pragma once
#include <graphics.h>
#include "Pictures.h"
class Button
{
public:
	Button(RECT rect, LPCTSTR path_img_idle, LPCTSTR path_img_holding, LPCTSTR path_img_pushed);
	~Button() = default;
	void ProcessEvent(const ExMessage& msg);
	void Draw();

protected:
	virtual void OnClick() = 0;		//纯虚函数，子类需重载

private:
	enum class Status	//状态枚举变量
	{
		Idle = 0,
		Holding,
		Pushed
	};

	bool CheckCursurPos(int x,int y);

private:
	RECT region;
	IMAGE img_idle;
	IMAGE img_holding;
	IMAGE img_pushed; 
	Status status = Status::Idle;

};

