#include "collectFiles.hpp"

nlohmann::json getAllFilesInPath(const std::filesystem::path path) {
    nlohmann::json allData = nlohmann::json::object();
    for (std::filesystem::recursive_directory_iterator entry(path), end; entry != end; ++entry) {
        if (entry->is_directory() && entry->path().filename().string().starts_with('.')) {
            entry.disable_recursion_pending();
            continue;
        }
        if (entry->is_regular_file()) {
            const auto directory = entry->path().parent_path().string();
            const auto fullpath = entry->path().string();
            const auto filename = fullpath.substr(fullpath.find_last_of('/') + 1);
            allData[directory].push_back(filename);
        }
    }
    return allData;
}
