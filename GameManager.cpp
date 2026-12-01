#include "GameManager.h"


GameManager::GameManager()
	:run(true), current_s(std::move(std::make_unique<STitle>())), record(std::make_unique<GameRecord>())
{
	current_s->Init(this);
}
GameManager& GameManager::GetI()
{
	static GameManager instance;
	return instance;
}
std::unique_ptr<GameBase> GameManager::GetS(int gs)
{
	switch (gs)
	{
	case STITLE:
		return std::make_unique<STitle>();
		break;
	case SGAME:
		return std::make_unique<SGame>();
		break;
	case SRESULT:
		return std::make_unique<SResult>();
		break;
	}
	return nullptr;
}
std::unique_ptr<GameRecord> GameManager::GetRe()
{
	
}
void GameManager::ChangeCS(std::unique_ptr<GameBase> next)
{
	current_s->Exit(this);
	current_s = std::move(next);
	current_s->Init(this);
}
void GameManager::ChangeCSRecord(std::unique_ptr<GameBase> next, CharaRecord rd)
{
	current_s->Exit(this);
	record->GetI().InputData(rd);
	current_s = std::move(next);
	current_s->Init(this);
}
void GameManager::Init()
{
	run = true;
	current_s = std::move(std::make_unique<STitle>());
	current_s->Init(this);
}
void GameManager::Update()
{
	current_s->Update(this);
}
void GameManager::LoopExit()
{
	run = false;
}