#include "parsecmd.hpp"

ParseInfo getParseInformation(const std::vector<std::string>& args_v) {
    if (args_v.size() > 3) {
        throw std::invalid_argument("At the moment, the program supports no more than one passed path");
    } 

} 
