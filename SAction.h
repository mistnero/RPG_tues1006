#pragma once
#include <iostream>
#include <conio.h>
#include <memory>

#include "GameManager.h"
#include "GameBase.h"


class GameManager;

class SAction :public GameBase
{
public:
	SAction()
	{

	}
	void Init(GameManager* manager);
	void Update(GameManager* manager);
	void Exit(GameManager* manager);
};