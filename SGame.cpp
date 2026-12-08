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

	//今見てる順位のキャラ番号が入る
	int who_rank = 0; 
	//見たい順位
	int record_r = 1;
	//ラウンドの最初
	bool round_check = true;
	
	
	while (true)
	{
		//ターン決定したか
		bool select_turn = false;

		//誰が速いかで順番を決める
		
		//ラウンドの最初のとき
		if (round_check)
		{
			//次のラウンド
			GameTurn::GetI().NextRound();
			//まず順位計算
			battle->CalcFastRank();
			//オフ
			round_check = false;
			//確認用ターン数をリセット
			battle->TurnCount(true);
		}
		
		
		//ループを回して
		for (int c = 0; c < ene_num + 1; c++)
		{
			//c+1のときの順位は誰か
			who_rank = battle->GetWhoFast(c + 1);
			//c+1位のキャラ番号はspd_rank
			//c+1位のキャラクターが今探している順番に一致したら
			if (record_r == c + 1)
			{
				//倒されたりなどでターン設定できないときはターンにならない
				//spd_rank番のキャラクターのターン判定が０のときだけターンになる
				if (GameTurn::GetI().JudgeTurnNext(who_rank) == 0)
				{
					/*for (int c = 0; c < ene_num + 1; c++)
					{
						std::cout
							<< "No:"
							<< c + 1
							<< " state:"
							<< GameTurn::GetI().JudgeTurnNext(who_rank)
							<< std::endl;
					}*/
				//	std::cout << "record_r=" << record_r << std::endl;
					//そこをターンに設定
					GameTurn::GetI().SetTurnTrue(who_rank);
					//ターン決定した
					select_turn = true;
					//次の順番にしておく
					record_r++;

					/*std::cout
						<< "SET="
						<< who_rank
						<< std::endl;*/

					//ループを抜ける
					break;
				}
				//エラー
				else if (GameTurn::GetI().JudgeTurnNext(c + 1) == -1)
				{
					std::cout << "エラー！" << std::endl;
					return;
					
				}
				
				//探してる順番がターン中、ターン済み、倒れたキャラクターであるなら１連の流れを１つ飛ばさなければならないので、

				//次へ
				record_r++;
				//最後だったら最初に戻るため、その準備をここでする

				//決まらなかった
				select_turn = false;
				//このまま抜ける
				break;
			}
			
		}
		//ループを抜けたら

		//数字が最後の準まで行ったら
		if (record_r > ene_num + 1)
		{
			//次は１
			record_r = 1;
			//次最初から
			round_check = true;
		}

		//ターンが決まっていない
		if (!select_turn)
		{
			continue;
		}

		
		/*for (int c = 0; c < ene_num + 1; c++)
		{
			std::cout << battle->GetRankWhoFast(c + 1) << std::endl;
			
		}*/
	//	std::cout << who_rank << std::endl;

		//誰のターンか決まったら誰がターゲットになるかを決める
		int target = 0;	//いったん０
		//ここでターンになっているキャラの名前を記録しておく
		std::string chara_name;
		std::string chara_num;	//キャラ番号（同種の敵用）
		std::string tage_name;
		std::string tage_num;	//タゲ版

		//ターンが敵かプレイヤーか
		if (GameTurn::GetI().GetTurn() == 1)
		{
			//プレイヤーのターンなら敵からランダムに選択(倒した相手は選択しない)
			/*target = GameRandom::GetI().GetR(1, ene_num) + 1;*/
			do { target = GameRandom::GetI().GetR(1, ene_num) + 1; } while (GameTurn::GetI().JudgeTurnNext(target) == 2);
			chara_num = " ";
			//1体目はなし、２体目以降数字
			if (target <= 2)
			{
				tage_num = " ";
			}
			else
			{
				tage_num = std::to_string(target - 1);
			}
			
		}
		else
		{
			//敵のターンならプレイヤーを狙う
			target = 1;
			//1体目はなし、２体目以降数字
			if (GameTurn::GetI().GetTurn() == 2)
			{
				chara_num = " ";
			}
			else
			{
				chara_num = std::to_string(GameTurn::GetI().GetTurn() - 1);
			}
			tage_num = " ";
		}
		chara_name = battle->GetCharaName(GameTurn::GetI().GetTurn());
		tage_name = battle->GetCharaName(target);

		//戦闘
		std::cout << std::endl;
		std::cout << chara_name << chara_num << std::flush;
		std::cout<< "のターン" << std::endl;
		//攻撃、ダメージどっちか
		bool aod = true;
		for(int btl=0;btl<2;btl++)
		{
			/*std::cout
				<< "TURN="
				<< GameTurn::GetI().GetTurn()
				<< std::endl;*/
			battle->OneBattle(GameTurn::GetI().GetTurn(), target, 1, aod);
			if (btl == 0)
			{
				//攻撃時

				std::cout << chara_name << chara_num << "の攻撃！" << std::endl;
				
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
				if (battle->JudgeCriticalAvoid(target, aod))
				{
					std::cout << tage_name << tage_num << "は攻撃を回避した！" << std::endl;
				}
				else
				{
					//ここでクリティカル判定する
					if (battle->JudgeCriticalAvoid(GameTurn::GetI().GetTurn(), true))
					{
						std::cout << "クリティカルヒットした！" << std::endl;
					}

					std::cout << tage_name << tage_num << "に" << battle->text_damage << "のダメージ！" << std::endl;
					int tn = GameTurn::GetI().GetTurn();
					if (battle->GetHP(target) == 0)
					{
						std::cout << tage_name << tage_num << "は倒れた！" << std::endl;
						//ターンを飛ばすために倒した番号を記録
						GameTurn::GetI().SetTurnEnd(target);
						/*std::cout
							<< "target="
							<< target
							<< " judge="
							<< GameTurn::GetI().JudgeTurnNext(target)
							<< std::endl;*/

						//プレイヤーが倒れたら
						if (target == 1)
						{
							//ゲームオーバーにする
							manager->ChangeCSRecord(manager->GetS(manager->SRESULT), battle->GetResult(false));
							return;
						}
						
					}
					else if (battle->GetHP(target) == -1)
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

		//急所・回避判定リセット
		battle->ResetCriticalAvoid();

		//この地点で動いているキャラクターが1人だけだったらプレイヤーとみなして終了する
		if (battle->CharaCount() == 1)
		{
			manager->ChangeCSRecord(manager->GetS(manager->SRESULT), battle->GetResult(true));
			return;
		}
		//０はありえないので
		else if (battle->CharaCount() == 0)
		{
			std::cout << "エラー：誰もいません" << std::endl;
			break;
		}
		
		//ターンの最後
		if (battle->TurnCount(false) == battle->CharaCount())
		{
			std::cout << std::endl;
			//状況の確認
			for (int cs = 0; cs < ene_num + 1; cs++)
			{
				std::cout << battle->GetCharaName(cs + 1) << std::endl;
				//倒れた
				if (GameTurn::GetI().JudgeTurnNext(cs + 1) == 2)
				{
					std::cout << "討伐" << std::endl;
				}
				//倒れてない
				else
				{
					std::cout << "残りHP" << battle->GetHP(cs + 1) << std::endl;
				}
			}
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
		
	}
	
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