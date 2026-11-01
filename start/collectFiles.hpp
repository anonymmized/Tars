#pragma once

#include <nlohmann/json.hpp>
#include <filesystem>

nlohmann::json getAllFilesInPath(const std::filesystem::path path);
