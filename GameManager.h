#pragma once
#include <memory>


#include "GameBase.h"
#include "STitle.h"
#include "SGame.h"
#include "SAction.h"
#include "SResult.h"

#include "GameRecord.h"

class GameManager
{
private:
	std::unique_ptr<GameBase> current_s;
//	std::unique_ptr<GameRecord> record;
	
public:
	bool run;
	
	GameManager();
	/*GameManager(const GameManager&) = delete;
	GameManager& operator=(const GameManager&) = delete;

	static GameManager& GetI();*/
	//
	enum
	{
		STITLE,
		SGAME,
		SACTION,
		SRESULT,
	};
	std::unique_ptr<GameBase> GetS(int gs);
	void ChangeCS(std::unique_ptr<GameBase> next);
	void ChangeCSRecord(std::unique_ptr<GameBase> next,CharaRecord rd);
	void ChangeCSPL(std::unique_ptr<GameBase> next, PlayerData p, PlayerJobData pj);
	void Init();
	void Update();
	void LoopExit();
	CharaRecord GetRecord();
	PlayerData GetPLD();
	PlayerJobData GetPLJD();
};