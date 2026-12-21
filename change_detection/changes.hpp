#pragma once

#include "../types.hpp"

#include <optional>
#include <vector>
#include <filesystem>
#include <nlohmann/json.hpp>

enum class ChangeType {
    Added,
    Modified,
    Deleted
};

struct FileChange {
    std::filesystem::path fullPath;
    ChangeType changeType;
    std::optional<FileInfo> baseline_info;
    std::optional<FileInfo> new_info;
};

std::vector<FileChange> compareSnapshots(const nlohmann::json& baselineSnp, const nlohmann::json& newSnp);
