#include "start.hpp"
#include "collectFiles.hpp"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <optional>
#include <chrono>
#include <thread>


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
        return std::filesystem::absolute(path).lexically_normal();
    }

    nlohmann::json loadJson() {
        std::ifstream file("./jsn.json");
        if (!file.is_open()) {
            throw std::runtime_error("The file was not opened");
        }
        nlohmann::json data = nlohmann::json::parse(file);
        return data;
    }

    void walkThroughPath(const std::filesystem::path& path) {
        std::this_thread::sleep_for(std::chrono::seconds(2));
        nlohmann::json baseline = loadJson();
        for (std::filesystem::recursive_directory_iterator it(path), end; it != end; ++it) {
            if (it->is_directory() && it->path().filename().string().starts_with('.')) {
                it.disable_recursion_pending();
                continue;
            }
            if (!it->is_regular_file()) {
                continue;
            }
            const auto& entry = *it;
            const auto directory = entry.path().parent_path().string();
            const auto filename = entry.path().filename().string();
            const auto oldHash = baseline.at(directory).at(filename).at(0).get<std::string>();
            FileInfo fi = getFileInfo(entry.path().c_str());
            if (fi.hash != oldHash) {
                std::cout << "! The file " << filename << " was changed !\n";
            }
        }
    }
};

void start(const std::optional<std::string> path_str) {
    std::filesystem::path abs_path = makeAbsolute(path_str);
    nlohmann::json allData = getAllFilesInPath(abs_path);
    uploadJson(allData);
    while (true) {
        walkThroughPath(abs_path);
    }
}
