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

#include "walker.h"

constexpr int MAP_WIDTH = {{ F_MAP_WIDTH }};
constexpr int MAP_HEIGHT = {{ F_MAP_HEIGHT }};
constexpr int BOX_NUM = {{ F_BOX_NUM }};
constexpr int PLAYER_START_X = {{ F_PLAYER_START_X }};
constexpr int PLAYER_START_Y = {{ F_PLAYER_START_Y }};
constexpr int BOX_START_X[BOX_NUM] = { {% for pos in F_BOX_POSITIONS %}{{ pos[1] }}{% if not loop.last %}, {% endif %}{% endfor %} };
constexpr int BOX_START_Y[BOX_NUM] = { {% for pos in F_BOX_POSITIONS %}{{ pos[0] }}{% if not loop.last %}, {% endif %}{% endfor %} };
constexpr int GOAL_X[BOX_NUM] = { {% for pos in F_GOAL_POSITIONS %}{{ pos[1] }}{% if not loop.last %}, {% endif %}{% endfor %} };
constexpr int GOAL_Y[BOX_NUM] = { {% for pos in F_GOAL_POSITIONS %}{{ pos[0] }}{% if not loop.last %}, {% endif %}{% endfor %} };

/*
	三进制，用于检查可推动性的查找表 LUT
	0x __ -> __  _# -> _#  _$ -> _$
	1x #_ -> #_  ## -> ##  #$ -> #$
	2x $_ -> _$  $# -> $#  $$ -> $$

	共九组，每组两格
*/
constexpr bit8 BOX_LUT[9][2] = {
	{}
};
// 放到常量内存避免共享内存的 bank conflict 等问题

/*
    与上面的 BOX_LUT 类似，但用于判断玩家是否可移动
*/
constexpr bool PLAYER_MOVABLE_LUT[9] = {
	true, true, true,
	false, false, false,
	true, false, false
};

/*
    地图，仅有墙 1 与空气 0 两种状态
	行主序储存
*/
constexpr bit1 MAP[MAP_HEIGHT * MAP_WIDTH] = { { % for num in F_MAP_BYTES %}{{ num }}{% if not loop.last %}, {% endif %}{% endfor %} } ;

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