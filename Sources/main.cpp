#include "../Headers/ShopManager.h"
#include <Windows.h>

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001); 

    ShopManager system;
    system.run();

    return 0;
}