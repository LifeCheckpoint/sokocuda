#ifndef WALKER_H
#define WALKER_H

#include <cuda_runtime.h>

using bit16 = uchar2;
using bit8 = unsigned char;
using bit1 = bool;

__host__ constexpr int _const_power(int base, int exp) {
    int res = 1;
    for (int i = 0; i < exp; ++i) res *= base;
    return res;
}

constexpr bit8 B_AIR = 0;
constexpr bit8 B_WALL = 1;
constexpr bit8 B_BOX = 2;

enum Direction {
	UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3, STAY = 4,

	UPX = 0, UPY = 1,
	DOWNX = 0, DOWNY = -1,
	LEFTX = -1, LEFTY = 0,
	RIGHTX = 1, RIGHTY = 0,
    STAYX = 0, STAYY = 0
};

constexpr Direction D_X_MAP[5] = { UPX, DOWNX, LEFTX, RIGHTX, STAYX };
constexpr Direction D_Y_MAP[5] = { UPY, DOWNY, LEFTY, RIGHTY, STAYY };

constexpr unsigned long long RND_SEED = 1145141919810ULL;

#endif