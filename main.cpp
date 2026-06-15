#include "ECommerceSystem.h"
#include <iostream>

int main() {
    // Enable ANSI escape codes on Windows
    #ifdef _WIN32
    system(""); // Trick to enable VT100 escape sequences on Windows 10+
    #endif

    std::cout << std::endl;
    std::cout << "  \033[1;35m╔══════════════════════════════════════════════════════╗\033[0m" << std::endl;
    std::cout << "  \033[1;35m║\033[0m                                                      \033[1;35m║\033[0m" << std::endl;
    std::cout << "  \033[1;35m║\033[0m     \033[1;37m★  PINNACLE E-COMMERCE SYSTEM  ★\033[0m               \033[1;35m║\033[0m" << std::endl;
    std::cout << "  \033[1;35m║\033[0m     \033[90mConsole-Based Shopping Experience\033[0m               \033[1;35m║\033[0m" << std::endl;
    std::cout << "  \033[1;35m║\033[0m                                                      \033[1;35m║\033[0m" << std::endl;
    std::cout << "  \033[1;35m╚══════════════════════════════════════════════════════╝\033[0m" << std::endl;
    std::cout << std::endl;

    ECommerceSystem system;
    system.run();

    return 0;
}
