		////事件处理部分
		//while (peekmessage(&msg))
		//{
		//		player.ProcessEvent(msg);
		//	
		//}

		////数据处理部分

		//	player.Move();
		//	UpdateBullets(bullet_list, player);
		//	GenerateEnemy(enemy_list);
		//	//敌人移动
		//	for (Enemy* enemy : enemy_list)
		//		enemy->Move(player);
		//	//检测玩家与敌人碰撞
		//	for (Enemy* enemy : enemy_list)
		//	{
		//		if (enemy->CheckPlayerCollision(player))
		//		{
		//			static TCHAR text[64];
		//			_stprintf_s(text, _T("最终得分:%d"), score);
		//			MessageBox(GetHWnd(), text, _T("游戏结束"), MB_OK);
		//			running = false;
		//			break;
		//		}
		//	}
		//	//检测敌人与子弹碰撞
		//	for (Enemy* enemy : enemy_list)
		//	{
		//		for (const Bullet& bullet : bullet_list)
		//		{
		//			if (enemy->CheckBulletCollision(bullet))
		//			{
		//				mciSendString(_T("play hit from 0"), NULL, 0, NULL);	//单次播放hit
		//				enemy->Hurt();
		//			}
		//		}
		//	}
		//	//移除生命值归零的敌人
		//	for (size_t i = 0; i < enemy_list.size(); i++)
		//	{
		//		Enemy* enemy = enemy_list[i];
		//		if (!enemy->CheckAlive())
		//		{
		//			std::swap(enemy_list[i], enemy_list.back());
		//			enemy_list.pop_back();
		//			delete enemy;
		//			score += 100;
		//		}
		//	}
		//

		////画面渲染部分
		//cleardevice();	//清空绘图
		//	putimage(0, 0, &img_background);
		//	player.Draw(screen.FPS);
		//	for (Enemy* enemy : enemy_list)
		//		enemy->Draw(screen.FPS);
		//	for (const Bullet& bullet : bullet_list)
		//		bullet.Draw();
		//	DrawPlayerScore(score);









		////事件处理部分
		//while (peekmessage(&msg))
		//{
		//	if (is_game_started)
		//		player.ProcessEvent(msg);
		//	else
		//	{
		//		game_start_button.ProcessEvent(msg);
		//		game_end_button.ProcessEvent(msg);
		//		running = game_end_button.Check();
		//		is_game_started = game_start_button.Check();
		//	}
		//}

		////数据处理部分
		//if (is_game_started)
		//{
		//	player.Move();
		//	UpdateBullets(bullet_list, player);
		//	GenerateEnemy(enemy_list);
		//	//敌人移动
		//	for (Enemy* enemy : enemy_list)
		//		enemy->Move(player);
		//	//检测玩家与敌人碰撞
		//	for (Enemy* enemy : enemy_list)
		//	{
		//		if (enemy->CheckPlayerCollision(player))
		//		{
		//			static TCHAR text[64];
		//			_stprintf_s(text, _T("最终得分:%d"), score);
		//			MessageBox(GetHWnd(), text, _T("游戏结束"), MB_OK);
		//			running = false;
		//			break;
		//		}
		//	}
		//	//检测敌人与子弹碰撞
		//	for (Enemy* enemy : enemy_list)
		//	{
		//		for (const Bullet& bullet : bullet_list)
		//		{
		//			if (enemy->CheckBulletCollision(bullet))
		//			{
		//				mciSendString(_T("play hit from 0"), NULL, 0, NULL);	//单次播放hit
		//				enemy->Hurt();
		//			}
		//		}
		//	}
		//	//移除生命值归零的敌人
		//	for (size_t i = 0; i < enemy_list.size(); i++)
		//	{
		//		Enemy* enemy = enemy_list[i];
		//		if (!enemy->CheckAlive())
		//		{
		//			std::swap(enemy_list[i], enemy_list.back());
		//			enemy_list.pop_back();
		//			delete enemy;
		//			score += 100;
		//		}
		//	}
		//}

		////画面渲染部分
		//cleardevice();	//清空绘图

		//if (is_game_started)
		//{
		//	putimage(0, 0, &img_background);
		//	player.Draw(screen.FPS);
		//	for (Enemy* enemy : enemy_list)
		//		enemy->Draw(screen.FPS);
		//	for (const Bullet& bullet : bullet_list)
		//		bullet.Draw();
		//	DrawPlayerScore(score);
		//}
		//else
		//{
		//	putimage(0, 0, &img_menu);
		//	game_start_button.Draw();
		//	game_end_button.Draw();
		//}