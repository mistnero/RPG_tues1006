#include "SGame.h"

void SGame::Init(GameManager* manager)
{
	std::cout << "----------------------------------------------" << std::endl;
	std::cout << "Game" << std::endl;
	std::cout << "----------------------------------------------" << std::endl;
}
void SGame::Update(GameManager* manager)
{
	std::string name;
	std::cout << "名前をつけてください" << std::endl;
	std::cin >> name;
	//敵１～３ランダムに決める
	int ene_num = GameRandom::GetI().GetR(1, ENE_MAX);
	//バトルクラスのポインタ
	std::unique_ptr<GameBattle> battle = std::make_unique<GameBattle>(name, 1, ene_num);
	//ターンクラスにキャラクター数を渡す
	GameTurn::GetI().SetTurnM(ene_num + 1);

	//今見てる順位
	int spd_rank = 0;
	//見たい順位
	int record_r = 1;
	

	while (true)
	{
		//誰が速いかで順番を決める
		for (int c = 0; c < ene_num + 1; c++)
		{
			spd_rank = battle->GetRankWhoFast(c + 1);
			//c+1番目のキャラクターの速さ順が今探している順番に一致したら
			if (record_r == spd_rank)
			{
				//倒されたりなどでターン設定できないときはターンにならない
				if (GameTurn::GetI().judgeTurnNext(c))
				{
					//そこをターンに設定
					GameTurn::GetI().SetTurnTrue(c);
					//次の順番
					record_r++;
					//ループを抜ける
					break;
				}
				
				
			}
			//数字が最後の準まで行ったら
			if (record_r > ene_num + 1)
			{
				//次のラウンド
				GameTurn::GetI().NextRound();
				record_r = 1;
			}
		}
		for (int c = 0; c < ene_num + 1; c++)
		{
			std::cout << battle->GetRankWhoFast(c+1) << std::endl;
		}
		

		//誰のターンか決まったら誰がターゲットになるかを決める
		int target = 0;	//いったん０
		//ここでターンになっているキャラの名前を記録しておく
		std::string chara_name;
		std::string tage_name;

		//ターンが敵かプレイヤーか
		if (GameTurn::GetI().GetTurn() == 1)
		{
			//プレイヤーのターンなら敵からランダムに選択
			target = GameRandom::GetI().GetR(1, ene_num) + 1;
			
		}
		else
		{
			//敵のターンならプレイヤーを狙う
			target = 1;
			
		}
		chara_name = battle->GetCharaName(GameTurn::GetI().GetTurn());
		tage_name = battle->GetCharaName(target);

		//戦闘
		std::cout << chara_name << "のターン" << std::endl;
		//攻撃、ダメージどっちか
		bool aod = true;
		for(int btl=0;btl<2;btl++)
		{
			battle->OneBattle(GameTurn::GetI().GetTurn(), target, 1, aod);
			if (btl == 0)
			{
				//攻撃時

				std::cout << chara_name << "の攻撃！" << std::endl;
				//クリティカル判定
				if (battle->JudgeCriticalAvoid(GameTurn::GetI().GetTurn(), aod))
				{
					std::cout << "クリティカルヒットした！" << std::endl;
				}
				while (true)
				{
					if (_kbhit())
					{
						if (_getch() == '\r')
						{
							break;
						}
					}
				}

				//ダメージに切り替え
				aod = false;
			}
			else
			{
				//ダメージ時
				
				//回避判定
				if (battle->JudgeCriticalAvoid(GameTurn::GetI().GetTurn(), aod))
				{
					std::cout << tage_name << "は攻撃を回避した！" << std::endl;
				}
				else
				{
					std::cout << tage_name << "に" << battle->text_damage << "のダメージ！" << std::endl;
					int tn = GameTurn::GetI().GetTurn();
					if (battle->GetHP(tn) == 0)
					{
						std::cout << tage_name << "は倒れた！" << std::endl;
						//ターンを飛ばすために倒した番号を記録
						GameTurn::GetI().SetTurnEnd(tn);
						//プレイヤーが倒れたら
						if (tn == 1)
						{
							//ゲームオーバーにする
							manager->ChangeCSRecord(manager->GetS(manager->SRESULT), battle->GetResult(false));
						}
						
					}
					else if (battle->GetHP(tn) == -1)
					{
						std::cout << "エラー：HPが正しく取得できていません" << std::endl;
					}
				}
			}
			
			
		}

		while(true)
		{
			if (_kbhit())
			{
				if (_getch() == '\r')
				{
					break;
				}
			}
		}

		//この地点で動いているキャラクターが1人だけだったらプレイヤーとみなして終了する
		if (battle->CharaCount() == 1)
		{
			break;
		}
		//０はありえないので
		else if (battle->CharaCount() == 0)
		{
			std::cout << "エラー：誰もいません" << std::endl;
			break;
		}
		
	}
	manager->ChangeCSRecord(manager->GetS(manager->SRESULT), battle->GetResult(true));
}
void SGame::Exit(GameManager* manager)
{
	std::cout << "----------------------------------------------" << std::endl;
	std::cout << "next" << std::endl;
	std::cout << "----------------------------------------------" << std::endl;
}

/*
struct CharaRecord
{
	bool win;
	std::string name;
	int now_level;
	int now_hp;
	int now_exp;
	int now_gold;
	int enemy_num;
	int ene_id[3];

};
*/