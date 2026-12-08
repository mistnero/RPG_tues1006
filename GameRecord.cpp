#include "GameRecord.h"



void GameRecord::InputData(CharaRecord rd)
{
	rdata = rd;
}
void GameRecord::InputPlayerData(PlayerData p, PlayerJobData pj)
{
	pd = p;
	pjd = pj;
}

CharaRecord GameRecord::OutputData()
{
	return rdata;
}

PlayerData GameRecord::OutputPLState()
{
	return pd;
}

PlayerJobData GameRecord::OutputPJState()
{
	return pjd;
}