#pragma once

#include <iostream>

#include "CharaData.h"
#include "GameRandom.h"

class Enemy
{
	EnemyData data;

	bool critical;
	bool avoid;
	
	bool move;

public:
	Enemy(const EnemyData& sdata);
	
	int Attack();

	int Damage(int patk,int pspd);
	int Damage2(int patk);

	int LookSPD();
	int LookHP();
	std::string LookName();
	int LookExpGold(bool exp_or_goldTF);

	bool KnowCritical();
	bool KnowAvoid();
	void ResetCA();
};
