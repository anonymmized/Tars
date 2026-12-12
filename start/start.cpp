#include "start.hpp"
#include "collectFiles.hpp"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <optional>

namespace {

    void checkPath(const std::filesystem::path& path_to_check) {
        if (!std::filesystem::exists(path_to_check)) {
            throw std::invalid_argument("Target path is not valid");
        }
    }

    void uploadJson(const nlohmann::json& data) {
        std::ofstream file("./jsn.json", std::ios::trunc);
        if (!file.is_open()) { 
            throw std::runtime_error("The file was not open");
        }
        file << data;
    }

    std::filesystem::path makeAbsolute(const std::optional<std::string>& path_str) {
        const std::filesystem::path path = path_str.value_or("/");
        checkPath(path);
        const auto abs_path = std::filesystem::absolute(path);
        size_t slash_pos = abs_path.string().rfind('/');
        return abs_path.string().substr(0, slash_pos + 1);
    }
};

void start(const std::optional<std::string> path_str) {
    std::filesystem::path abs_path = makeAbsolute(path_str);
    nlohmann::json allData = getAllFilesInPath(abs_path);
    uploadJson(allData);
}
