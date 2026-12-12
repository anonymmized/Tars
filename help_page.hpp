#pragma once

#include <iostream>

void printHelpPage() {
    std::cout << "This is Tars - a perfect file integrity monitoring system\n";
    std::cout << "\tHelp Page\n";
    std::cout << "./prog start\t\t  start without target path will enable program for hole system in recursive mode\n";
    std::cout << "./prog start <path>\t  start with target path will enable program for picked path in recursive mode\n";
    std::cout << "./prog stop\t\t  stop without target path will stop program for all running processes\n";
    std::cout << "./prog stop <path>\t  stop with target path will stop program for picked path in recursive mode\n";
    std::cout << "./prog logs | ./prog -l\t  will print all logs from log file in system folder\n";
    std::cout << "./prog help | ./prog -h\t  will print this help page\n";
}
