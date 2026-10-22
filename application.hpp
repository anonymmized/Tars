#pragma once

#include <string>
#include <vector>
#include "parsecmd.hpp"

class Application {
private:
    ParseInfo parseInfo;
public:
    Application(int _argc, char** _argv) {
        std::vector<std::string> args_v;
        for (int i = 0; i < _argc; i++) {
            args_v.emplace_back(_argv[i]);
        }
        parseInfo = getParsedInformation(args_v);
    }
    void run();
};
