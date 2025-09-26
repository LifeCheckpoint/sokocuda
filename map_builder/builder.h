#ifndef SOKOMAP_H
#define SOKOMAP_H

#include <string>
#include <jinja2cpp/template.h>

constexpr int MAX_MAP_SIDELEN = 64;

using bit8 = unsigned char;

// 固定地图数据
constexpr char CH_AIR = '_';
constexpr char CH_AIR2 = '-';
constexpr char CH_WALL = '#';
constexpr char CH_GOAL = '.';

// 可变地图数据
constexpr char CH_BOX = '$';
constexpr char CH_BOX_ON_GOAL = '*';
constexpr char CH_PLAYER = '@';
constexpr char CH_PLAYER_ON_GOAL = '+';

constexpr bit8 B_AIR = 0;
constexpr bit8 B_WALL = 1;

// mapfile.h model
std::string MAPFILE_H_MODEL = R"(// This file is auto-generated.

#ifndef MAPFILE_H
#define MAPFILE_H

#include <cuda_runtime.h>

__host__ constexpr int _const_power(int base, int exp) {
    int res = 1;
    for (int i = 0; i < exp; ++i) res *= base;
    return res;
}

using bit8 = unsigned char;

constexpr bit8 B_AIR = 0;
constexpr bit8 B_WALL = 1;

constexpr int MAP_WIDTH = {{ F_MAP_WIDTH }};
constexpr int MAP_HEIGHT = {{ F_MAP_HEIGHT }};
constexpr int MAP_COMPRESSED_WIDTH = {{ F_MAP_COMPRESSED_WIDTH }};
constexpr int BOX_NUM = {{ F_BOX_NUM }};
constexpr int PLAYER_START_X = {{ F_PLAYER_START_X }};
constexpr int PLAYER_START_Y = {{ F_PLAYER_START_Y }};
constexpr int BOX_START_X[BOX_NUM] = { {% for pos in F_BOX_POSITIONS %}{{ pos[1] }}{% if not loop.last %}, {% endif %}{% endfor %} };
constexpr int BOX_START_Y[BOX_NUM] = { {% for pos in F_BOX_POSITIONS %}{{ pos[0] }}{% if not loop.last %}, {% endif %}{% endfor %} };
constexpr int GOAL_X[BOX_NUM] = { {% for pos in F_GOAL_POSITIONS %}{{ pos[1] }}{% if not loop.last %}, {% endif %}{% endfor %} };
constexpr int GOAL_Y[BOX_NUM] = { {% for pos in F_GOAL_POSITIONS %}{{ pos[0] }}{% if not loop.last %}, {% endif %}{% endfor %} };

{% if F_MULTI_BOX_PUSHING %}#define MULTI_BOX_PUSHING{% endif %}

/*
	用于检查可推动性的查找表 LUT
	对于 n 个箱子，至多需要检查 n + 1 个朝向格的状态
	为了保证 shared memory 可以存下，尽可能不要超过 8 个箱子
	每个格子的状态可能是墙、箱子、空地，因此可用三进制 hash 表示为至多 3^(n + 1) 个查找
	查找到的结果为一个字节，表示最大推动箱子数取值

	Example.
	设共有 5 个箱子，玩家前面的格子状态为 $$$$_$#
	一般来讲遇到墙和空地的情况比箱子多，为了让 hash 值小的概率较大，置空 = 0，墙 = 1，箱子 = 2
	hash = 2*3^5 + 2*3^4 + 2*3^3 + 2*3^2 + 0*3^1 + 1*3^0 = 721
	此时对应的 LUT[721] = 0b00000100，即最大推动箱子数为 4
*/
constexpr bit8 BOX_LUT[ _const_power(3, BOX_NUM + 1) ] = { {% for val in F_BOX_LUT %}{{ val }}{% if not loop.last %}, {% endif %}{% endfor %} };

constexpr bit8 MAP[MAP_HEIGHT][MAP_COMPRESSED_WIDTH] = {
    {% for row in F_MAP_COMPRESSED_DATA %}{ {% for cell in row %}{{ cell }}{% if not loop.last %}, {% endif %}{% endfor %} }{% if not loop.last %},{% endif %}
    {% endfor %}
};

#endif
)";

inline jinja2::Template& get_mapfile_template() {
	static jinja2::Template tpl;
	static bool initialized = false;
	if (!initialized) {
		tpl.Load(MAPFILE_H_MODEL);
		initialized = true;
	}
	return tpl;
}

#endif