#include "parsecmd.hpp"
#include "help_page.hpp"
#include <vector>
#include <iostream>
#include <algorithm>

ParseInfo getParsedInformation(const std::vector<std::string>& args_v) {
    if (args_v.size() > 3) {
        throw std::invalid_argument("At the moment, the program supports no more than one passed path");
    }
    if (args_v.size() == 1) {
        throw std::invalid_argument("The program should accept arguments");
    }
    static const std::vector<std::pair<Command, std::string>> commands_v = {
        {Command::Start, "start"},
        {Command::Stop, "stop"},
        {Command::Logs, "logs"},
        {Command::Logs, "-l"},
        {Command::Help, "help"},
        {Command::Help, "-h"}
    };
    auto it = std::find_if(commands_v.begin(), commands_v.end(), 
            [&](const auto& entry) { return entry.second == args_v[1]; });
    if (it == commands_v.end()) {
        printHelpPage();
        throw std::invalid_argument("Wrong argument " + args_v[1]);
    }
    std::cout << "Command: " << it->second << '\n';
    ParseInfo parseInfo;
    parseInfo.command = it->first;
    switch (parseInfo.command) {
        case Command::Start:
        case Command::Stop:
            if (args_v.size() > 2) {
                parseInfo.targetPath = args_v[2];
                std::cout << "Target path: " << *parseInfo.targetPath << '\n';
            } else {
                std::cout << (parseInfo.command == Command::Start ? "Start" : "Stop");
                std::cout << " command was called without arguments\n";
            }
            break;
        case Command::Help:
            printHelpPage();
            break;
        default:
            break;
    }
    return parseInfo;
} 
