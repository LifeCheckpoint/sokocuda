#include "builder.h"

#include <CLI/CLI.hpp>
#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>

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

    return 0;
}