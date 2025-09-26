#include "builder.h"

#include <CLI/CLI.hpp>
#include <iostream>
#include <string>
#include <format>
#include <fstream>
#include <vector>
#include <cmath>

std::vector<std::string> map_data;
std::pair<int, int> player_position = {-1, -1};
std::vector<std::pair<int, int>> box_positions;
std::vector<std::pair<int, int>> goal_positions;

void loadMapFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Can not open file " << filename << std::endl;
        return;
    }
    std::string line;
    int height = 0, width = 0;
    while (std::getline(file, line)) {
        if (line.length() > MAX_MAP_SIDELEN) {
            std::cerr << "Line exceeds maximum length of " << MAX_MAP_SIDELEN << ": " << line << std::endl;
            exit(1);
        }
        if (height >= MAX_MAP_SIDELEN) {
            std::cerr << "Map exceeds maximum height of " << MAX_MAP_SIDELEN << std::endl;
            exit(1);
        }

        width = std::max(width, static_cast<int>(line.length()));

        for (int idx = 0; idx < line.length(); ++idx) {
            char ch = line[idx];
            if (ch == CH_AIR2) {
                line.replace(idx, 1, 1, CH_AIR); // Treat '-' as air
            } else if (ch == CH_PLAYER) {
                if (player_position.first != -1) {
                    std::cerr << "Multiple player positions found!" << std::endl;
                    exit(1);
                }

                player_position = {height, idx};
                line.replace(idx, 1, 1, CH_AIR); // Replace player with air

            } else if (ch == CH_PLAYER_ON_GOAL) {
                if (player_position.first != -1) {
                    std::cerr << "Multiple player positions found!" << std::endl;
                    exit(1);
                }

                player_position = {height, idx};
                goal_positions.emplace_back(height, idx); // 记录目标位置
                line.replace(idx, 1, 1, CH_GOAL); // Replace player on goal with goal
                
            } else if (ch == CH_BOX) {
                box_positions.emplace_back(height, idx);
                line.replace(idx, 1, 1, CH_AIR); // Replace box with air

            } else if (ch == CH_BOX_ON_GOAL) {
                box_positions.emplace_back(height, idx);
                goal_positions.emplace_back(height, idx); // 记录目标位置
                line.replace(idx, 1, 1, CH_GOAL); // Replace box on goal with goal

            } else if (ch == CH_GOAL) {
                goal_positions.emplace_back(height, idx); // 记录目标位置

            } else if (ch != CH_AIR && ch != CH_WALL) {
                std::cerr << "Invalid character '" << ch << "' in map at line " << height + 1 << ", column " << idx + 1 << std::endl;
                exit(1);
            }
        }

        map_data.push_back(line);
        height++;
    }

    if (player_position.first == -1) {
        std::cerr << "No player position found in the map!" << std::endl;
        exit(1);
    }

    if (box_positions.size() != goal_positions.size()) {
        std::cerr << "Number of boxes (" << box_positions.size() << ") does not match number of goals (" << goal_positions.size() << ")!" << std::endl;
        exit(1);
    }

    // Fill with air
    for (auto& row : map_data) {
        row.resize(width, CH_AIR);
    }

    file.close();
}

bit8** compress_map() {
    int h = map_data.size(), w = map_data[0].size();
    int cw = (w + 3) / 4;  // 压缩后的宽度
    
    // 分配内存并初始化为0
    bit8** result = new bit8*[h];
    for(int i = 0; i < h; i++) result[i] = new bit8[cw]();
    
    // 逐字符映射打包
    for(int r = 0; r < h; r++) {
        for(int c = 0; c < w; c++) {
            int bits = (map_data[r][c] == CH_AIR) ? B_AIR : B_WALL;
            result[r][c / 4] |= bits << ((c % 4) * 2); // 每 4 个字符打包成一个字节
        }
    }
    
    return result;
}

// 生成BOX_LUT查找表
std::vector<int> generate_box_lut(int box_num) {
    int lut_size = static_cast<int>(std::pow(3, box_num + 1));
    std::vector<int> lut(lut_size, 0);
    
    // 对于每一个可能的状态组合
    for (int state = 0; state < lut_size; ++state) {
        int temp_state = state;
        std::vector<int> grid_states(box_num + 1);
        
        // 解析三进制状态：空地=0, 墙=1, 箱子=2
        for (int i = 0; i <= box_num; ++i) {
            grid_states[i] = temp_state % 3;
            temp_state /= 3;
        }
        
        // 计算最大推动箱子数
        int max_pushable = 0;
        for (int i = 0; i < box_num; ++i) {
            if (grid_states[i] == 2) { // 当前位置是箱子
                // 检查后面是否可以推动
                bool can_push = true;
                for (int j = i + 1; j <= box_num; ++j) {
                    if (grid_states[j] == 1) { // 遇到墙
                        can_push = false;
                        break;
                    } else if (grid_states[j] == 0) { // 遇到空地
                        break;
                    }
                    // 如果是箱子(2)，继续检查
                }
                
                if (can_push) {
                    // 计算连续箱子数
                    int consecutive_boxes = 1;
                    for (int j = i + 1; j < box_num && grid_states[j] == 2; ++j) {
                        consecutive_boxes++;
                    }
                    max_pushable = std::max(max_pushable, consecutive_boxes);
                }
            }
        }
        
        lut[state] = max_pushable;
    }
    
    return lut;
}

int main(int argc, char* argv[]) {
    CLI::App builder_app{"SokoCUDA Map Builder"};
    
    std::string filename = "map";
    bool using_test = false;
    bool dis_overwrite_h = false;
    bool multi_box_pushing = false;

    builder_app.add_option("-f,--file", filename, "Map file")
        ->check(CLI::ExistingFile)
        ->default_val("map");
    builder_app.add_flag("-t,--test", using_test, "Use test mode")
        ->default_val("false");
    builder_app.add_flag("-d,--disable_overwrite", dis_overwrite_h, "Don't overwrite the summary file")
        ->default_val("false");
    builder_app.add_flag("-m,--multi_box_pushing", multi_box_pushing, "Enable multi-boxex pushing")
        ->default_val("false");

    try {
        builder_app.parse(argc, argv);
    } catch (const CLI::ParseError &e) {
        return builder_app.exit(e);
    }

    loadMapFromFile(filename);

    for (const auto& row : map_data) {
        std::cout << row << std::endl;
    }
    std::cout << "Player position: (" << player_position.first << ", " << player_position.second << ")" << std::endl;
    std::cout << "Box positions: ";
    for (const auto& pos : box_positions) {
        std::cout << "(" << pos.first << ", " << pos.second << ") ";
    }
    std::cout << std::endl;

    bit8** compressed_map = compress_map();
    
    // 准备模板数据
    jinja2::ValuesMap templateData;
    int mapWidth = static_cast<int>(map_data[0].size());
    int mapHeight = static_cast<int>(map_data.size());
    int compressedWidth = (mapWidth + 3) / 4;  // 压缩后的宽度
    
    templateData["F_MAP_WIDTH"] = mapWidth;
    templateData["F_MAP_HEIGHT"] = mapHeight;
    templateData["F_MAP_COMPRESSED_WIDTH"] = compressedWidth;
    templateData["F_BOX_NUM"] = static_cast<int>(box_positions.size());
    templateData["F_PLAYER_START_X"] = player_position.second;
    templateData["F_PLAYER_START_Y"] = player_position.first;
    
    // 准备箱子位置数据
    jinja2::ValuesList boxPositions;
    for (const auto& pos : box_positions) {
        jinja2::ValuesList position;
        position.push_back(jinja2::Value(pos.first));   // y
        position.push_back(jinja2::Value(pos.second));  // x
        boxPositions.push_back(jinja2::Value(position));
    }
    templateData["F_BOX_POSITIONS"] = boxPositions;
    
    // 准备目标位置数据
    jinja2::ValuesList goalPositions;
    for (const auto& pos : goal_positions) {
        jinja2::ValuesList position;
        position.push_back(jinja2::Value(pos.first));   // y
        position.push_back(jinja2::Value(pos.second));  // x
        goalPositions.push_back(jinja2::Value(position));
    }
    templateData["F_GOAL_POSITIONS"] = goalPositions;
    
    // 设置多箱推动标志
    templateData["F_MULTI_BOX_PUSHING"] = multi_box_pushing;
    
    // 生成BOX_LUT查找表
    std::vector<int> box_lut = generate_box_lut(static_cast<int>(box_positions.size()));
    jinja2::ValuesList lutData;
    for (int val : box_lut) {
        lutData.push_back(jinja2::Value(val));
    }
    templateData["F_BOX_LUT"] = lutData;
    
    // 准备压缩后的地图数据
    jinja2::ValuesList compressedMapData;
    for (int r = 0; r < mapHeight; r++) {
        jinja2::ValuesList row;
        for (int c = 0; c < compressedWidth; c++) {
            row.push_back(jinja2::Value(static_cast<int>(compressed_map[r][c])));
        }
        compressedMapData.push_back(jinja2::Value(row));
    }
    templateData["F_MAP_COMPRESSED_DATA"] = compressedMapData;
    
    // 生成mapfile.h
    if (!dis_overwrite_h) {
        auto& tpl = get_mapfile_template();
        std::string result = tpl.RenderAsString(templateData).value();
        
        std::ofstream outFile("mapfile.h");
        if (outFile.is_open()) {
            outFile << result;
            outFile.close();
            std::cout << "Generated mapfile.h successfully!" << std::endl;
        } else {
            std::cerr << "Failed to create mapfile.h" << std::endl;
            return 1;
        }
    } else {
        std::cout << "Skipped overwriting mapfile.h" << std::endl;
    }
    
    // 清理内存
    for (int i = 0; i < map_data.size(); i++) {
        delete[] compressed_map[i];
    }
    delete[] compressed_map;

    return 0;
}