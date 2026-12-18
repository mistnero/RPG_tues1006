#pragma once
#include <memory>
#include "MapData.h"



class MapSpot;

//階層1つ分で扱うクラス
//正解ルートを決め、それ以外の派生したルートは行き止まりにするイメージいまのとこ
class MapLevel
{
	MapFloor floor;
	std::unique_ptr<MapSpot> spots[POINT_MAX];

public:
	MapLevel(const MapFloor& mfloor);
	//ここでポイントを生産する関数を用意
	int CreateSpot(int point_num);
};

