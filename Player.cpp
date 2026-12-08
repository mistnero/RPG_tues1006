#include "Player.h"

Player::Player(const std::string& na, const PlayerData& pd, const PlayerJobData& jd)
	:data(pd), jdata(jd), critical(false), avoid(false)
{
	data.name = na;
	data.job = jdata.job;
	data.hp = (int)((float)data.hp * jdata.hp);
	data.atk = (int)((float)data.atk * jdata.atk);
	data.def = (int)((float)data.def * jdata.def);
	data.spd = (int)((float)data.spd * jdata.spd);
}

int Player::Attack()
{
	int rand = GameRandom::GetI().GetR(1, 100);
	static bool cri = false;
	float bonus = (float)GameRandom::GetI().GetR(0, 20);
	float atk = (float)data.atk + ((float)data.atk * (bonus / 100.0f));
//	std::cout << data.name << "の攻撃！" << std::endl;
	if (rand > 90)
	{
		critical = true;
		cri = true;
	}

	if (cri)
	{
	//	std::cout << "クリティカルヒットした！" << std::endl;
		const float C = 1.5f;
		cri = false;
		return (int)(atk * C);
	}
	return atk;
}

int Player::Damage(int eatk, int espd)
{
	int rand = GameRandom::GetI().GetR(1, 100);
	static bool avo = false;
	if (rand > 90)
	{
		avoid = true;
		avo = true;
	}
	else if (espd < data.spd)
	{
		if (rand > 75)
		{
			avoid = true;
			avo = true;
		}
	}

	if (avo)
	{
	//	std::cout << data.name << "は攻撃を回避した！" << std::endl;
		avo = false;
		return 0;
	}

	
	//５～１０
	int drand = rand = GameRandom::GetI().GetR(5, 10);
	//防御が高いと最低値2、最大5
	if (eatk <= data.def)
	{
		drand = GameRandom::GetI().GetR(2, 5);
	}
	//削った後のダメージ
	int da = eatk - (int)((float)data.def / (float)drand);
	//ここでダメージがマイナスになるのを防ぐ
	if (da <= 0)
	{
		da = 1;
	}
//	std::cout << data.name << "に" << (eatk - drand) / rand << "のダメージ！" << std::endl;
	data.hp -= da;
	if (data.hp <= 0)
	{
		data.hp = 0;
	}
	return da;
}

int Player::Damage2(int eatk) {
	if (eatk < 0)
	{
		std::cout <<  "０ダメージ！" << std::endl;
		return 0;
	}
	if (data.hp - (eatk - data.def) < 0)
	{
		std::cout << data.name << "に" << data.hp << "のダメージ！" << std::endl;
		data.hp = 0;
		return data.hp;
	}
	if (eatk-data.def > 100)
	{
		
		data.hp -= 100;
		std::cout << data.name << "に" << 100 << "のダメージ！" << std::endl;
		return 100;
	}
	
	data.hp -= eatk-data.def;
	std::cout<<data.name<<"に"<<eatk-data.def<<"のダメージ！"<<std::endl;
	return eatk-data.def;
}

int Player::LookSPD()
{
	return data.spd;
}
int Player::LookHP()
{
	return data.hp;
}
std::string Player::LookName()
{
	return data.name;
}
int Player::LookLevel()
{
	return data.level;
}

bool Player::KnowCritical()
{
	return critical;
}
bool Player::KnowAvoid()
{
	return avoid;
}
void Player::ResetCA()
{
	critical = false;
	avoid = false;
}