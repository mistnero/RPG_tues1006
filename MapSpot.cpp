#include "MapSpot.h"
#include "GameRandom.h"

MapSpot::MapSpot(const MapPoint& mpoint)
	:point(mpoint),event(0)
{
	//この地点の派生地点の状態を決める
	for(int bb=0;bb<WAY_MAX;bb++)
	{
		if(bb<point.way_num)
		{
			//60パーセントでイベントあり(1,-1)
			int r = GameRandom::GetI().GetR(1, 100);
			if(r<=60)
			{
				int r2= GameRandom::GetI().GetR(1, 100);
				//半々の確率でプラス・マイナス
				if (r2 <= 50)
				{
					point.next_event[bb] = 1;
				}
				else
				{
					point.next_event[bb] = -1;
				}
			}
			else
			{
				point.next_event[bb] = 0;
			}
		}
		else
		{
			point.next_event[bb] = 0;
		}
	}
}

//選択（移動量を入れると１～指定数で返す）
int MapSpot::SelectNext(int mov_dir_num)
{
	int one = mov_dir_num / abs(mov_dir_num);
	int count = 0;
	while (true)
	{
		point.now_select += one;
		if (point.now_select > point.way_num)
		{
			point.now_select = 0;
		}
		else if (point.now_select <= 0)
		{
			point.now_select = point.way_num;
		}
		count++;
		if (abs(mov_dir_num) == count)
		{
			break;
		}
		if (count > 100)
		{
			//エラー判定
			return -1;
		}
	}
	return point.now_select;
}
int MapSpot::GetES()
{
	if (point.event_state>=-1&& point.event_state<=1)
	{
		return point.event_state;
	}
	return 0;
}

//この地点のイベント状態を設定
int MapSpot::SetEventState(int es)
{
	if (es >= -1 && es <= 1)
	{
		point.event_state = es;
		return 0;
	}
	return -1;
}
//この地点の派生地点のイベント状態を渡す
int MapSpot::GetNextEvent()
{
	int array = point.now_select - 1;
	if (array < 0 || array >= point.way_num)
	{
		return 0;
	}
	return point.next_event[array];
}

//地点処理更新
void MapSpot::Update()
{
	

}