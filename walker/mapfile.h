// This file is auto-generated.

#ifndef MAPFILE_H
#define MAPFILE_H

#include "walker.h"

constexpr int MAP_WIDTH = 8;
constexpr int MAP_HEIGHT = 8;
constexpr int BOX_NUM = 5;
constexpr int PLAYER_START_X = 1;
constexpr int PLAYER_START_Y = 1;
constexpr int BOX_START_X[BOX_NUM] = { 7, 2, 4, 5, 7 };
constexpr int BOX_START_Y[BOX_NUM] = { 2, 4, 4, 4, 4 };
constexpr int GOAL_X[BOX_NUM] = { 6, 7, 11, 12, 13 };
constexpr int GOAL_Y[BOX_NUM] = { 3, 3, 3, 3, 3 };

/*
    地图，仅有墙 1 与空气 0 两种状态
	行主序，在 texture 中作为 2D 储存
*/
constexpr bit1 MAP[MAP_HEIGHT * MAP_WIDTH] = {
	1, 1, 1, 1, 1, 1, 1, 1,
	1, 0, 0, 0, 0, 2, 0, 1,
	1, 0, 1, 1, 0, 0, 0, 1,
	1, 0, 0, 2, 0, 1, 0, 1,
	1, 0, 2, 1, 1, 1, 0, 1,
	1, 0, 0, 0, 0, 0, 0, 1,
	1, 2, 0, 2, 0, 0, 0, 1,
	1, 1, 1, 1, 1, 1, 1, 1
};

#endif
