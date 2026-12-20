#pragma once

#include "../types.hpp"

#include <nlohmann/json.hpp>
#include <filesystem>

nlohmann::json getAllFilesInPath(const std::filesystem::path path);
FileInfo getFileInfo(const char* path);
