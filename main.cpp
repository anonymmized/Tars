#include <exception>
#include <iostream>
#include "application.hpp"

int main(int argc, char** argv) {
    try {
        Application app(argc, argv);
        //arr.run();
    } catch (std::exception& e) {
        std::cerr << e.what() << '\n';
    }
    return 0;
}
