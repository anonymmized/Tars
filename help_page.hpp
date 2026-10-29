#pragma once

#include <iostream>

void printHelpPage() {
    std::cout << "This is Tars - a perfect file integrity monitoring system\n";
    std::cout << "\tHelp Page\n";
    std::cout << "./prog start\tstart without target path will enable program for hole system in recursive mode\n";
    std::cout << "./prog start <path>\tstart with target path will enable program for picked path in recursive mode\n";
    std::cout << "./prog stop\tstop without target path will stop program for all running processes\n";
    std::cout << "./prog stop <path>\tstop with target path will stop program for picked path in recursive mode\n";
    std::cout << "./prog logs | ./prog -l\twill print all logs from log file in system folder\n";
    std::cout << "./prog help | ./prog -h\twill print this help page\n";
}
