#include "builder.h"

#include <CLI/CLI.hpp>
#include <iostream>
#include <string>
#include <fstream>

std::vector<std::string> map_data;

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
        map_data.push_back(line);
        height++;
    }

    // Fill with air
    for (auto& row : map_data) {
        row.resize(width, CH_AIR);
    }

    file.close();
}

int main(int argc, char* argv[]) {
    CLI::App builder_app{"SokoCUDA Map Builder"};
    
    std::string filename = "map";
    bool using_test = false;
    bool dis_overwrite_h = false;

    builder_app.add_option("-f,--file", filename, "Map file")
        ->check(CLI::ExistingFile)
        ->default_val("map");
    builder_app.add_flag("-t,--test", using_test, "Use test mode")
        ->default_val("false");
    builder_app.add_flag("-d,--disable_overwrite", dis_overwrite_h, "Don't overwrite the summary file")
        ->default_val("false");

    try {
        builder_app.parse(argc, argv);
    } catch (const CLI::ParseError &e) {
        return builder_app.exit(e);
    }

    std::cout << "Map file: " << filename << std::endl;
    std::cout << "Test mode: " << (using_test ? "ON" : "OFF") << std::endl;
    std::cout << "Disable overwrite summary file: " << (dis_overwrite_h ? "YES" : "NO") << std::endl;

    loadMapFromFile(filename);
    for (const auto& line : map_data) {
        std::cout << line << std::endl;
    }

    return 0;
}