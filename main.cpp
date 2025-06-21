#include <graphics.h>
#include <string>
#include "Animation.h"
#include "Player.h"
#include "Bullet.h"
#include "Enemy.h"
#include "Screen.h"
#include "Pictures.h"
#include "Button.h"
#include "GameStartButton.h"
#include "GameEndButton.h"
#pragma comment(lib,"Winmm.lib")	//播放音乐前提条件

int idx_current_anim = 0;
const int PLAYER_ANIM_NUM = 6;
const int BUTTON_WIDTH = 192;
const int BUTTON_HEIGHT = 75;

IMAGE img_player_left[PLAYER_ANIM_NUM];
IMAGE img_player_right[PLAYER_ANIM_NUM];

bool running = true;
bool is_game_started = false;

void GenerateEnemy(std::vector<Enemy*>& enemy_list)
{
	const int INTERVAL = 50;
	static int counter = 0;
	if((++counter) % INTERVAL == 0)
		enemy_list.push_back(new Enemy());
}
void UpdateBullets(std::vector<Bullet>& bullet_list,const Player& player)
{
	double radial_speed = 0.0045;	//径向波动速度
	double tanget_speed = 0.0055;	//切向波动速度
	double radian_inverval = 2 * 3.14159 / bullet_list.size();	//子弹弧度间隔
	double radius = 100 + 25 * sin(GetTickCount() * radial_speed);	//子弹径向距离
	POINT player_position = player.GetPosition();
	for (size_t i = 0; i < bullet_list.size(); i++)
	{
		double radian = GetTickCount() * tanget_speed + radian_inverval * i;	//当前子弹弧度
		bullet_list[i].position.x = (player_position.x + player.FRAME_WIDTH / 2) + (int)(radius * sin(radian));
		bullet_list[i].position.y = (player_position.y + player.FRAME_HEIGHT / 2) + (int)(radius * cos  (radian));
	}
}
void DrawPlayerScore(int score)
{
	static TCHAR text[64];
	_stprintf_s(text, _T("SCORE:%d"), score);

	setbkmode(TRANSPARENT);				// 设置文字背景为透明模式
	settextcolor(RGB(100, 141, 143));	// 设置文字颜色
	outtextxy(30, 30, text);			// 在屏幕坐标(10,10)处输出文本
}

int main()
{
	initgraph(screen.WINDOW_WIDTH, screen.WINDOW_HEIGHT);

	mciSendString(_T("open mus/bgm.mp3 alias bgm"), NULL, 0, NULL);	//向媒体控制接口发送命令,打开bgm.mp3文件并取名为bgm
	mciSendString(_T("open mus/hit.mp3 alias hit"), NULL, 0, NULL);
	//这里先为全局外部变量赋值，再定义player对象，这样player对象构造中对全局外部变量的使用才有对应值
	pic_player_left = new Pictures(_T("img/paimon_left_%d.png"), 6);
	pic_player_right = new Pictures(_T("img/paimon_right_%d.png"), 6);
	pic_enemy_left = new Pictures(_T("img/bee_left_%d.png"), 6);
	pic_enemy_right = new Pictures(_T("img/bee_right_%d.png"), 6);

	int score = 0;
	ExMessage msg;
	Player player;
	IMAGE img_menu, img_background;
	RECT region_startgame_button, region_endgame_button;

	std::vector<Bullet> bullet_list(3);
	std::vector<Enemy*> enemy_list;

	region_startgame_button.left = (screen.WINDOW_WIDTH - BUTTON_WIDTH) / 2;
	region_startgame_button.right = region_startgame_button.left + BUTTON_WIDTH;
	region_startgame_button.top = 430;
	region_startgame_button.bottom = region_startgame_button.top + BUTTON_HEIGHT;

	region_endgame_button.left = (screen.WINDOW_WIDTH - BUTTON_WIDTH) / 2;
	region_endgame_button.right = region_endgame_button.left + BUTTON_WIDTH;
	region_endgame_button.top = 550;
	region_endgame_button.bottom = region_endgame_button.top + BUTTON_HEIGHT;

	GameStartButton game_start_button = GameStartButton(region_startgame_button, _T("img/ui_start_idle.png"), _T("img/ui_start_holding.png"), _T("img/ui_start_pushed.png"));
	GameEndButton game_end_button = GameEndButton(region_endgame_button, _T("img/ui_quit_idle.png"), _T("img/ui_quit_holding.png"), _T("img/ui_quit_pushed.png"));

	loadimage(&img_menu, _T("img/menu.png"));
	loadimage(&img_background, _T("img/background.png"));

	BeginBatchDraw();	//建立窗口缓冲区

	
	while (running)
	{
		DWORD start_time = GetTickCount();

		//事件处理部分
		while (peekmessage(&msg))
		{
			if (is_game_started)
				player.ProcessEvent(msg);
			else
			{
				game_start_button.ProcessEvent(msg);
				game_end_button.ProcessEvent(msg);
				running = game_end_button.Check();
				is_game_started = game_start_button.Check();
			}
		}

		//数据处理部分
		if (is_game_started)
		{
			player.Move();
			UpdateBullets(bullet_list, player);
			GenerateEnemy(enemy_list);
			//敌人移动
			for (Enemy* enemy : enemy_list)
				enemy->Move(player);
			//检测玩家与敌人碰撞
			for (Enemy* enemy : enemy_list)
			{
				if (enemy->CheckPlayerCollision(player))
				{
					static TCHAR text[64];
					_stprintf_s(text, _T("最终得分:%d"), score);
					MessageBox(GetHWnd(), text, _T("游戏结束"), MB_OK);
					running = false;
					break;
				}
			}
			//检测敌人与子弹碰撞
			for (Enemy* enemy : enemy_list)
			{
				for (const Bullet& bullet : bullet_list)
				{
					if (enemy->CheckBulletCollision(bullet))
					{
						mciSendString(_T("play hit from 0"), NULL, 0, NULL);	//单次播放hit
						enemy->Hurt();
					}
				}
			}
			//移除生命值归零的敌人
			for (size_t i = 0; i < enemy_list.size(); i++)
			{
				Enemy* enemy = enemy_list[i];
				if (!enemy->CheckAlive())
				{
					std::swap(enemy_list[i], enemy_list.back());
					enemy_list.pop_back();
					delete enemy;
					score += 100;
				}
			}
		}

		//画面渲染部分
		cleardevice();	//清空绘图

		if (is_game_started)
		{
			putimage(0, 0, &img_background);
			player.Draw(screen.FPS);
			for (Enemy* enemy : enemy_list)
				enemy->Draw(screen.FPS);
			for (const Bullet& bullet : bullet_list)
				bullet.Draw();
			DrawPlayerScore(score);
		}
		else
		{
			putimage(0, 0, &img_menu);
			game_start_button.Draw();
			game_end_button.Draw();
		}

		FlushBatchDraw();	//覆盖缓冲区

		DWORD end_time = GetTickCount();
		DWORD delta_time = end_time - start_time;	//每次循环对应时间
		if (delta_time < screen.FPS)
		{
			Sleep(screen.FPS - delta_time);
		}

	}

	delete pic_player_left;
	delete pic_player_right;
	delete pic_enemy_left;
	delete pic_enemy_right;

	EndBatchDraw();

	return 0;
}