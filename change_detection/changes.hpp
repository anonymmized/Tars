#pragma once

#include "start/collectFiles.hpp"

#include <optional>
#include <vector>
#include <nlohmann/json.hpp>

enum class ChangeType {
    Added,
    Modified,
    Deleted
};

struct FileChange {
    ChangeType changeType;
    std::optional<FileInfo> baseline_snapshot;
    std::optional<FileInfo> new_snapshot;
};

std::vector<FileChange> compareSnapshots(const nlohmann::json& baselineSnp, const nlohmann::json& newSnp);
