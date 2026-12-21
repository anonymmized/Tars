#include "changes.hpp"
#include "../types.hpp"

#include <nlohmann/json.hpp>
#include <unordered_map>

namespace {
    FileInfo parseFileInfo(const std::filesystem::path& path, const nlohmann::json& metadata) {
        FileInfo fileInfo{};
        fileInfo.name = path.filename().string();
        fileInfo.hash = metadata.at(0).get<std::string>();
        fileInfo.mode = metadata.at(1).get<uint32_t>();
        fileInfo.gid = metadata.at(2).get<uint32_t>();
        fileInfo.uid = metadata.at(3).get<uint32_t>();
        fileInfo.size = metadata.at(4).get<int64_t>();
        fileInfo.mtime = metadata.at(5).get<int64_t>();
        return fileInfo;
    }
    
    size_t getTotalFiles(const nlohmann::json& jsn) {
        size_t totalFiles = 0;
        for (const auto& dir : jsn) {
            totalFiles += dir.size();
        }
        return totalFiles;
    }

    std::unordered_map<std::filesystem::path, FileInfo> getFilesMap(const nlohmann::json& jsn) {
        std::unordered_map<std::filesystem::path, FileInfo> files_map;
        size_t totalFiles = getTotalFiles(jsn);
        files_map.reserve(totalFiles);
        for (const auto& [dir, files] : jsn.items()) {
            for (const auto& [filename, metadata] : files.items()) {
                std::filesystem::path fullPath = std::filesystem::path(dir) / filename;
                files_map[fullPath] = parseFileInfo(fullPath, metadata);
            }
        }
        return files_map;
    }

}

std::vector<FileChange> compareSnapshots(const nlohmann::json& baselineSnp, const nlohmann::json& newSnp) {
    auto baseline_map = getFilesMap(baselineSnp);
    std::vector<FileChange> changes;
    for (const auto& [dir, files] : newSnp.items()) {
        for (const auto& [filename, metadata] : files.items()) {
            std::filesystem::path fullPath = std::filesystem::path(dir) / filename;
            FileInfo newFileInfo = parseFileInfo(fullPath, metadata);
            auto it = baseline_map.find(fullPath);
            if (it != baseline_map.end()) {
                if (it->second != newFileInfo) {
                    FileChange change{};
                    change.fullPath = fullPath;
                    change.changeType = ChangeType::Modified;
                    change.baseline_info = it->second;
                    change.new_info = newFileInfo;
                    changes.push_back(change);
                } 
                baseline_map.erase(it);
            } else {
                FileChange change{};
                change.fullPath = fullPath;
                change.changeType = ChangeType::Added;
                change.new_info = newFileInfo;
                changes.push_back(change);
            }
        }
    }
    for (const auto& [key, value] : baseline_map) {
        FileChange change{};
        change.fullPath = key;
        change.changeType = ChangeType::Deleted;
        change.baseline_info = value;
        changes.push_back(change);
    }
    return changes;
}
