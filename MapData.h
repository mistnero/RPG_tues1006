#pragma once

#include <string>

//マップの情報をここで用意

#define WAY_MAX 3
#define  POINT_MAX 30
#define ANSWER_POINT_MAX 10
//分岐する同じ位置の地点数を絞る
#define SAME_POINT_MAX 5

//そのポイントの分かれ道、アイテムなどの存在
struct MapPoint
{
	int point_id;
	int way_num;
	int now_select;
	int event_state;
	int next_event[WAY_MAX];
};
//量産してフロアを作る

//そのフロアのポイント数など
struct MapFloor
{
	int floor_id;
	//何回ポイントを作成したか
	int point_make_num;
	//ポイントが何個あるか
	int point_num;
	//同じ地点の数（分岐）
	int same_point_num;
	//正解の場所（分岐用）
	int answer_point_num;
	int now_point;
	int event_num;
	bool goal;
};
//量産して階層を作る

//階層数など
struct MapStage
{
	std::string stageName;
	int floor_num;
	int now_floor;
	bool goal;
};

//全体の管理(idなどは量産するとき用)
struct DungeonData
{
	int id;
	std::string name;
	int floor_max;
	int point_max;
};