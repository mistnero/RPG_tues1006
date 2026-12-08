#include "GameBattle.h"

GameBattle::GameBattle(const std::string& name, int pjID, int en)
	:ene_n(en), pl(PlayerF::CreateP(name, pjID)), chara_state{ B_NORMAL_DATA,B_NORMAL_DATA,B_NORMAL_DATA,B_NORMAL_DATA },
	footfast{ 0,0,0,0 }, calc_do(false), last_damage(0), turn_num(0), text_damage(0)
{
	for (int i = 0; i < ENE_MAX; i++)
	{
		
		if(i<ene_n)
		{
			ene_id[i] = GameRandom::GetI().GetR(1, EnemyIDLimit(pl->LookLevel()));
			ene[i] = EnemyF::CreateE(ene_id[i]);
		}
		else
		{
			ene_id[i] = -1;
			ene[i] = nullptr;
			chara_state[i + 1] = B_NO_DATA;
			footfast[i + 1] = -1;
		}
	}
}
GameBattle::~GameBattle()
{

}

int GameBattle::EnemyIDLimit(int pl_level)
{
	if (pl_level <= 1)
	{
		return 1;
	}
	else if (pl_level <= 5)
	{
		return 3;
	}
	else if (pl_level <= 10)
	{
		return 5;
	}
	else
	{
		return 6;
	}

	return 0;
}

bool GameBattle::OneBattle(int whoturn, int whotarget, int atk_num, bool atk_or_damageTF)
{
	switch (whoturn)
	{
		//プレイヤーのターン
	case 1:
		//非存在、自傷になるので防ぐ
		if (whotarget == 1 || whotarget - 1 > ene_n)
		{
			last_damage = 0;
			return false;
		}

		//攻撃処理
		if (atk_or_damageTF)
		{
			for (int da = 0; da < atk_num; da++)
			{
				//ダメージを足す
				last_damage += pl->Attack();
			}
			return true;
		}
		//ダメージ処理
		else
		{
			//-プレイヤー、-配列で２引く
			//ダメージ
			text_damage = ene[whotarget - 2]->Damage(last_damage, pl->LookSPD());
			//倒れたら状態を変更
			if (ene[whotarget - 2]->LookHP() <= 0)
			{
				chara_state[whotarget - 1] = B_END_DATA;
			}
			//ダメージをリセット
			last_damage = 0;
			//ダメージ時に１ターン経過
			turn_num++;
			return true;
		}
		break;

		//以降敵のターン
	case 2:
		//プレイヤー以外がターゲットにならないように
		if (whotarget != 1)
		{
			last_damage = 0;
			return false;
		}

		//攻撃処理
		if (atk_or_damageTF)
		{
			for (int da = 0; da < atk_num; da++)
			{
				//ダメージを足す
				last_damage += ene[whoturn - 2]->Attack();
			}
			return true;
		}
		//ダメージ処理
		else
		{
			//ダメージ
			text_damage = pl->Damage(last_damage, ene[whoturn - 2]->LookSPD());
			
			//倒れたら状態を変更
			if (pl->LookHP() <= 0)
			{
				chara_state[whotarget - 1] = B_END_DATA;
				
			}
			//ダメージをリセット
			last_damage = 0;
			//ダメージ時に１ターン経過
			turn_num++;
			return true;
		}
		break;

	case 3:
		if (whotarget != 1)
		{
			last_damage = 0;
			return false;
		}

		//攻撃処理
		if (atk_or_damageTF)
		{
			for (int da = 0; da < atk_num; da++)
			{
				//ダメージを足す
				last_damage += ene[whoturn - 2]->Attack();
			}
			return true;
		}
		//ダメージ処理
		else
		{
			//ダメージ
			text_damage = pl->Damage(last_damage, ene[whoturn - 2]->LookSPD());
			//倒れたら状態を変更
			if (pl->LookHP() <= 0)
			{
				chara_state[whotarget - 1] = B_END_DATA;
			}
			//ダメージをリセット
			last_damage = 0;
			//ダメージ時に１ターン経過
			turn_num++;
			return true;
		}
		break;

	case 4:
		if (whotarget != 1)
		{
			last_damage = 0;
			return false;
		}

		//攻撃処理
		if (atk_or_damageTF)
		{
			for (int da = 0; da < atk_num; da++)
			{
				//ダメージを足す
				last_damage += ene[whoturn - 2]->Attack();
			}
			return true;
		}
		//ダメージ処理
		else
		{
			//ダメージ
			text_damage = pl->Damage(last_damage, ene[whoturn - 2]->LookSPD());
			//倒れたら状態を変更
			if (pl->LookHP() <= 0)
			{
				chara_state[whotarget - 1] = B_END_DATA;
			}
			//ダメージをリセット
			last_damage = 0;
			//ダメージ時に１ターン経過
			turn_num++;
			return true;
		}
		break;
	}


	return false;
}

//ターンを数える(trueで０にリセット)
int GameBattle::TurnCount(bool reset)
{
	if (reset)
	{
		turn_num = 0;
	}
	return turn_num;
}
//総キャラクター数（動けるキャラ）
int GameBattle::CharaCount()
{
	int count = 0;
	for (int c = 0; c < ene_n + 1; c++)
	{
		if (chara_state[c] == B_END_DATA)
		{
			continue;
		}
		count++;
	}
	return count;
}

////誰が足早い（１（プレイヤー）～４で入力して順番を返す）
//int GameBattle::GetRankWhoFast(int fastnum)
//{
//	//順位順
//	int cfast[ENE_MAX + 1];
//
//	if (fastnum > ene_n + 1)
//	{
//		return -1;
//	}
//	//もう順位が出ていたら比較を禁止する
//	bool nouse[ENE_MAX + 1] = { false,false,false,false };
//	//仮最速(プレイヤー)
//	int fast_num = 1;
//	int fast_spd = pl->LookSPD();
//
//	//順位だしループ
//	for (int lc = 0; lc < ene_n + 1; lc++)
//	{
//		//禁止されてない仮最速候補を探す
//		for (int ffc = 0; ffc < ene_n + 1; ffc++)
//		{
//			if (nouse[ffc])
//			{
//				continue;
//			}
//			fast_num = ffc + 1;
//			if (ffc != 0)
//			{
//				fast_spd = ene[ffc - 1]->LookSPD();
//				break;
//			}
//			fast_spd = pl->LookSPD();
//		}
//
//		//比較用ループ
//		for (int c = 0; c < ene_n + 1; c++)
//		{
//			//自分と比較しない
//			if (c + 1 == fast_num)
//			{
//				continue;
//			}
//			//禁止ナンバーは入らない
//			if (nouse[c])
//			{
//				continue;
//			}
//
//			//一応-1が配列に入らないように
//			if (c == 0)
//			{
//				continue;
//			}
//			//速ければ更新
//			else if (fast_spd < ene[c-1]->LookSPD())
//			{
//				fast_num = c + 1;
//				fast_spd = ene[c - 1]->LookSPD();
//			}
//			////同じでランダム判定
//			//else if (fast_spd == ene[c - 1]->LookSPD())
//			//{
//			//	int per = GameRandom::GetI().GetR(1, 100);
//			//	if (per <= 50)
//			//	{
//			//		fast_num = c + 1;
//			//		fast_spd = ene[c - 1]->LookSPD();
//			//	}
//			//}
//			//同じでも変えない
//			
//			
//		}
//		//結果が出たら
//		//順位を記録
//		cfast[lc] = fast_num;
//		//その番号を以降のループで使用禁止に
//		nouse[fast_num - 1] = true;
//		//ここで指定番号と合致したら
//		if (fastnum == cfast[lc])
//		{
//			//順番を返す
//			return lc + 1;
//		}
//		
//	}
//	
//	//何も出なければ通過エラーとして０
//	return 0;
//	
//	
//}

//順位計算
void GameBattle::CalcFastRank()
{
	
	//もう順位が出ていたら比較を禁止する
	bool nouse[ENE_MAX + 1] = { false,false,false,false };
	//仮最速(プレイヤー)
	int fast_num = 1;
	int fast_spd = pl->LookSPD();

	//順位だしループ
	for (int lc = 0; lc < ene_n + 1; lc++)
	{
		//禁止されてない仮最速候補を探す
		for (int ffc = 0; ffc < ene_n + 1; ffc++)
		{
			if (nouse[ffc])
			{
				continue;
			}
			fast_num = ffc + 1;
			//プレイヤーを通過していたら敵数値に切り替え
			if (ffc != 0)
			{
				fast_spd = ene[ffc - 1]->LookSPD();
				break;
			}
			//これで最初の比較元がプレイヤーからになる
			fast_spd = pl->LookSPD();
		}

		//比較用ループ
		for (int c = 0; c < ene_n + 1; c++)
		{
			//自分と比較しない
			if (c + 1 == fast_num)
			{
				continue;
			}
			//禁止ナンバーは入らない
			if (nouse[c])
			{
				continue;
			}

			//一応-1が配列に入らないように
			if (c == 0)
			{
				continue;
			}
			//速ければ更新
			else if (fast_spd < ene[c - 1]->LookSPD())
			{
				fast_num = c + 1;
				fast_spd = ene[c - 1]->LookSPD();
			}
			//同じでランダム判定
			else if (fast_spd == ene[c - 1]->LookSPD())
			{
				int per = GameRandom::GetI().GetR(1, 100);
				if (per <= 50)
				{
					fast_num = c + 1;
					fast_spd = ene[c - 1]->LookSPD();
				}
			}

		}
		//結果が出たら
		//順位を記録
		footfast[lc] = fast_num;
		//その番号を以降のループで使用禁止に
		nouse[fast_num - 1] = true;
	}

	//終わったら計算完了の合図
	calc_do = true;
}
//誰が足早い（見たい順位（１～max４）で入力して順番（１（プレイヤー）～max４）を返す）
int GameBattle::GetWhoFast(int rank)
{
	//計算していたら
	if(calc_do)
	{
		//結果を渡す
		for (int c = 0; c < ene_n + 1; c++)
		{
			if (rank == c + 1)
			{
				return footfast[c];
			}
		}
	}
	//通過したら０
	return 0;
}

//キャラの名前を出す
std::string GameBattle::GetCharaName(int whonum)
{
	if (whonum == 1)
	{
		return pl->LookName();
	}
	else if (whonum > 1 && whonum <= ene_n + 1)
	{
		return ene[whonum - 2]->LookName();
	}
	return "No_Data";
}

//特殊行動判定 １（プレイヤー）～４で指定、急所モードか回避モードか（常に指定キャラの状態で判定）
bool GameBattle::JudgeCriticalAvoid(int whonum, bool critical_or_avoidTF)
{
	if (whonum<1 || whonum>ene_n + 1)
	{
		return false;
	}

	//critical
	if(critical_or_avoidTF)
	{
		if (whonum == 1)
		{
			return pl->KnowCritical();
		}
		return ene[whonum - 2]->KnowCritical();
	}
	//avoid
	else
	{
		if (whonum == 1)
		{
			return pl->KnowAvoid();
		}
		return ene[whonum - 2]->KnowAvoid();
	}
	return false;
}
//特殊判定のリセット
void GameBattle::ResetCriticalAvoid()
{
	pl->ResetCA();
	for (int e = 0; e < ene_n; e++)
	{
		ene[e]->ResetCA();
	}
}

//指定キャラクターのHPを返す
int GameBattle::GetHP(int whonum)
{
	if (whonum<1 || whonum>ene_n + 1)
	{
		return -1;
	}

	if (whonum == 1)
	{
		return pl->LookHP();
	}
	else
	{
		return ene[whonum - 2]->LookHP();
	}

	return -1;
}

CharaRecord GameBattle::GetResult(bool win)
{
	CharaRecord cr;
	cr.win = win;
	cr.name = pl->LookName();
	cr.now_level = pl->LookLevel();
	cr.now_hp = pl->LookHP();
	int exp = 0 , gold = 0;
	for (int e = 0; e < ene_n; e++)
	{
		exp += ene[e]->LookExpGold(true);
		gold += ene[e]->LookExpGold(false);
		cr.ene_id[e] = ene_id[e];
	}
	cr.now_exp = exp;
	cr.now_gold = gold;
	cr.enemy_num = ene_n;

	return cr;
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