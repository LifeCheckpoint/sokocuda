#ifndef SOKOMAP_H
#define SOKOMAP_H

constexpr short MAX_MAP_SIDELEN = 64;

using bit8 = char;

// 固定地图数据
constexpr char CH_AIR = '_';
constexpr char CH_WALL = '#';
constexpr char CH_GOAL = '.';

// 可变地图数据
constexpr char CH_BOX = '$';
constexpr char CH_BOX_ON_GOAL = '*';
constexpr char CH_PLAYER = '@';

constexpr bit8 B_AIR = 0;
constexpr bit8 B_WALL = 1;
constexpr bit8 B_GOAL = 2;

#endif