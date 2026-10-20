#pragma once

#include <string>
#include <optional>

enum class Command {
    Start,
    Stop,
    Logs,
    Help
};

struct ParseInfo {
    Command command = Command::Help;
    std::optional<std::string> targetPath = std::nullopt;
};

ParseInfo getParseInformation(const std::vector<std::string>& args_v);
