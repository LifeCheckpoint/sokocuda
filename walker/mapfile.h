// This file is auto-generated.
#ifndef MAPFILE_H
#define MAPFILE_H

#include <cuda_runtime.h>

using bit8 = char;

constexpr bit8 B_AIR = 0;
constexpr bit8 B_WALL = 1;
constexpr bit8 B_GOAL = 2;

constexpr int MAP_WIDTH = 15;
constexpr int MAP_HEIGHT = 8;
constexpr int MAP_COMPRESSED_WIDTH = 4;
constexpr int BOX_NUM = 5;
constexpr int PLAYER_START_X = 10;
constexpr int PLAYER_START_Y = 4;
constexpr int BOX_START_X[BOX_NUM] = { 7, 2, 4, 5, 7 };
constexpr int BOX_START_Y[BOX_NUM] = { 2, 4, 4, 4, 4 };

constexpr bit8 MAP[MAP_HEIGHT][MAP_COMPRESSED_WIDTH] = {
    { 0, 84, 1, 0 },
    { 84, 5, 1, 0 },
    { 4, 0, 85, 21 },
    { 69, -95, -127, 26 },
    { 1, 16, 0, 16 },
    { 1, 0, 84, 16 },
    { 85, 21, 68, 21 },
    { 0, 80, 5, 0 }
    
};

#endif
