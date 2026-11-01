#include "start.hpp"
#include "collectFiles.hpp"

#include <iostream>
#include <filesystem>
#include <string>
#include <optional>

namespace {
    void isValidPath(const std::filesystem::path& path_to_check) {
        if (!std::filesystem::exists(path_to_check)) {
            throw std::invalid_argument("Target path is not valid");
        }
    }
};

void start(const std::optional<std::string> path_str) {
    if (path_str) {
        isValidPath(*path_str);
    }
    std::filesystem::path path_fs = path_str.value_or("/");
    nlohmann::json allData = getAllFilesInPath(path_fs);
}
