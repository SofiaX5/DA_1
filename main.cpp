#include <iostream>
#include "DisplayMenu.h"
#include <sstream>

int main() {
    DisplayMenu displayMenu = DisplayMenu();
    displayMenu.menu = Menu();
    displayMenu.menu.loadInfos();
    displayMenu.Base();
    return 0;
}
