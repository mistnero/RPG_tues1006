#pragma once
#include <memory>


#include "GameBase.h"
#include "STitle.h"
#include "SGame.h"
#include "SResult.h"

#include "GameRecord.h"

class GameManager
{
private:
	std::unique_ptr<GameBase> current_s;
	std::unique_ptr<GameRecord> record;
	GameManager();
public:
	bool run;
	

	GameManager(const GameManager&) = delete;
	GameManager& operator=(const GameManager&) = delete;

	static GameManager& GetI();
	//
	enum
	{
		STITLE,
		SGAME,
		SRESULT,
	};
	std::unique_ptr<GameBase> GetS(int gs);
	std::unique_ptr<GameRecord> GetRe();
	void ChangeCS(std::unique_ptr<GameBase> next);
	void ChangeCSRecord(std::unique_ptr<GameBase> next,CharaRecord rd);
	void Init();
	void Update();
	void LoopExit();

};