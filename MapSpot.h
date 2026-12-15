#pragma once
#include "MapData.h"

//マップの内1地点につき行う処理の管理クラス
//データで受け取ったイベント状態（1:プラスイベント　-1:マイナスイベント　0:何もなし）を見る
class MapSpot
{
	//マップの１地点データ
	MapPoint point;
	int event;

public:
	//コンストラクタ
	MapSpot(const MapPoint& mpoint);
	//選択（移動量を入れると１～指定数で返す）
	int SelectNext(int mov_dir_num);
	//地点処理更新
	void Update();
	//イベント判定
	int GetES();
	//この地点のイベント状態を設定
	int SetEventState(int es);
	//この地点の派生地点のイベント状態を渡す
	int GetNextEvent();
};