#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include <iostream>
#include "MenuUI.hpp"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    #ifdef _MSVC_LANG
    std::cout << _MSVC_LANG << '\n';
#else
    std::cout << __cplusplus << '\n';
#endif
    
#endif

    try {
        MenuUI::run();
    } catch (const std::exception& ex) {
        std::cerr << "Критическая ошибка: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}