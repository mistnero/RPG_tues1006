#pragma once

#include<string>

#include "GameBase.h"
#include "GameManager.h"
#include "CharaData.h"

class GameRecord
{
	CharaRecord rdata;
	GameRecord(){}

public:
	GameRecord(const GameRecord&) = delete;
	GameRecord& operator= (const GameRecord&) = delete;
	static GameRecord& GetI()
	{
		static GameRecord instance;
		return instance;
	}
	void InputData(CharaRecord rd)
	{
		rdata = rd;
	}
	CharaRecord OutputData()
	{
		return rdata;
	}
};
