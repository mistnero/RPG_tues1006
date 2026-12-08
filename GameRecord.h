#pragma once

#include<string>

#include "GameBase.h"
#include "GameManager.h"
#include "CharaData.h"

class GameRecord
{
	CharaRecord rdata;
	PlayerData pd;
	PlayerJobData pjd;

	GameRecord(){}

public:
	GameRecord(const GameRecord&) = delete;
	GameRecord& operator= (const GameRecord&) = delete;
	static GameRecord& GetI()
	{
		static GameRecord instance;
		return instance;
	}
	
	void InputData(CharaRecord rd);
	void InputPlayerData(PlayerData p, PlayerJobData pj);

	CharaRecord OutputData();
	PlayerData OutputPLState();
	PlayerJobData OutputPJState();

	
};
