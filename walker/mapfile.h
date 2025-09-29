// This file is auto-generated.

#ifndef MAPFILE_H
#define MAPFILE_H

#include "walker.h"

constexpr int MAP_WIDTH = 8;
constexpr int MAP_HEIGHT = 8;
constexpr int BOX_NUM = 5;
constexpr int PLAYER_START_X = 1;
constexpr int PLAYER_START_Y = 1;
constexpr int BOX_START_X[BOX_NUM] = { 5, 3, 2, 1, 3 };
constexpr int BOX_START_Y[BOX_NUM] = { 1, 3, 4, 6, 6 };

// 游戏状态结构体 - AoS模式，确保内存连续访问
struct GameState {
    bit8 player_x;             // 玩家位置 X
    bit8 player_y;             // 玩家位置 Y
    bit8 boxes_x[BOX_NUM];     // 箱子位置 X
    bit8 boxes_y[BOX_NUM];     // 箱子位置 Y
};

/*
    地图，仅有墙 1 与空气 0 两种状态
	行主序，在 texture 中作为 2D 储存
*/
constexpr bit1 MAP[MAP_HEIGHT * MAP_WIDTH] = {
	1, 1, 1, 1, 1, 1, 1, 1,
	1, 0, 0, 0, 0, 0, 0, 1,
	1, 0, 1, 1, 0, 0, 0, 1,
	1, 0, 0, 0, 0, 1, 0, 1,
	1, 0, 0, 1, 1, 1, 0, 1,
	1, 0, 0, 0, 0, 0, 0, 1,
	1, 0, 0, 0, 0, 0, 0, 1,
	1, 1, 1, 1, 1, 1, 1, 1
};

#endif
