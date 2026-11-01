#include <nlohmann/json.hpp>
#include <filesystem>
#include <string>
#include <iostream>
#include <fstream>

struct PassedPath {
    nlohmann::json all_data;
    bool recursive = false;
};

bool isValidPath(const std::filesystem::path& path_to_check) {
    if (!std::filesystem::is_regular_file(path_to_check)) {
        throw std::invalid_argument("Target file is not exist");
    } 
    if (!std::filesystem::is_directory(path_to_check)) {
        throw std::invalid_argument("Target directory is no exist");
    }
    return true;
}

PassedPath getAllFilesInPath(const std::filesystem::path path) {
    PassedPath passedPath;
    passedPath.all_data = nlohmann::json::object();
    for (std::filesystem::recursive_directory_iterator entry(path), end; entry != end; ++entry) {
        if (entry->is_directory() && entry->path().filename().string().starts_with('.')) {
            entry.disable_recursion_pending();
            continue;
        } 
        if (entry->is_regular_file()) {
            const auto directory = entry->path().parent_path().string();
            const auto fullpath = entry->path().string();
            const auto filename = fullpath.substr(fullpath.find_last_of('/') + 1);
            passedPath.all_data[directory].push_back(filename);
        }
    }
    return passedPath;
}

int main(int argc, char** argv) {
    //std::string str_path = argv[1];
    std::filesystem::path fs_path = argv[1];
    if (!std::filesystem::exists(fs_path)) {
        std::cerr << "There is no such file or directory\n";
        return 1;
    }
    PassedPath passedPath = getAllFilesInPath(fs_path);
    std::ofstream outfile("result.json");
    if (!outfile.is_open()) {
        std::cerr << "The file result.json was not opened\n";
        return 1;
    }
    outfile << passedPath.all_data.dump(4);
    std::cout << "The result was saved\n";
    return 0;
}
