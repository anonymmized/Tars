#pragma once

#include <string>
#include <vector>

class Application {
private:
    std::vector<std::string> args_v;
public:
    Application(int _argc, char** _argv) {
        for (const auto& arg : argv) {
            args_v.emplace_back(arg);
        }
    }
    void run();
};
