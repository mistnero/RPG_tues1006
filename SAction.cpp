#include "SAction.h"

void SAction::Init(GameManager* manager)
{
	std::cout << "----------------------------------------------" << std::endl;
	std::cout << "Action" << std::endl;
	std::cout << "----------------------------------------------" << std::endl;
}

void SAction::Update(GameManager* manager)
{

}

void SAction::Exit(GameManager* manager)
{
	std::cout << "----------------------------------------------" << std::endl;
	std::cout << "next" << std::endl;
	std::cout << "----------------------------------------------" << std::endl;
}

//ここでやりたいこと
/*
こことは別でマップクラスを作成、現在地を記録しながら移動とイベントを繰り返す
アクション→バトル→リザルト→アクション・・・のシーン移動が必要なので
プレイヤーの情報をすべて受け取るマネージャー関数を作る
SGame（バトル）から名前の決定権を取り上げてタイトルでやるようにしたい

*/