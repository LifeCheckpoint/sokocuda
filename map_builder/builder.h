#ifndef SOKOMAP_H
#define SOKOMAP_H

#include <string>
#include <jinja2cpp/template.h>

constexpr int MAX_MAP_SIDELEN = 64;

using bit8 = char;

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
constexpr bit8 B_GOAL = 2;

// mapfile.h model
std::string MAPFILE_H_MODEL = R"(// This file is auto-generated.
#ifndef MAPFILE_H
#define MAPFILE_H

#include <cuda_runtime.h>

using bit8 = char;

constexpr bit8 B_AIR = 0;
constexpr bit8 B_WALL = 1;
constexpr bit8 B_GOAL = 2;

constexpr int MAP_WIDTH = {{ F_MAP_WIDTH }};
constexpr int MAP_HEIGHT = {{ F_MAP_HEIGHT }};
constexpr int MAP_COMPRESSED_WIDTH = {{ F_MAP_COMPRESSED_WIDTH }};
constexpr int BOX_NUM = {{ F_BOX_NUM }};
constexpr int PLAYER_START_X = {{ F_PLAYER_START_X }};
constexpr int PLAYER_START_Y = {{ F_PLAYER_START_Y }};
constexpr int BOX_START_X[BOX_NUM] = { {% for pos in F_BOX_POSITIONS %}{{ pos[1] }}{% if not loop.last %}, {% endif %}{% endfor %} };
constexpr int BOX_START_Y[BOX_NUM] = { {% for pos in F_BOX_POSITIONS %}{{ pos[0] }}{% if not loop.last %}, {% endif %}{% endfor %} };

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