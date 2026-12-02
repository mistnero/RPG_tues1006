#include "GameRecord.h"



void GameRecord::InputData(CharaRecord rd)
{
	rdata = rd;
}
CharaRecord GameRecord::OutputData()
{
	return rdata;
}