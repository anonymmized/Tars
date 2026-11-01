#include "application.hpp"
#include "parsecmd.hpp"
#include "help_page.hpp"
#include "start/start.hpp"

void Application::run() {
   switch (parseInfo.command) {
        case Command::Start: 
            start(parseInfo.targetPath);
            break;
        case Command::Stop:
            std::cout << "Under development\n";
            break;
        case Command::Logs:
            std::cout << "Under development\n";
            break;
        case Command::Help:
            printHelpPage();
            break;
        default:
            break;
   } 
}
