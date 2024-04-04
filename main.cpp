#include <iostream>
#include "DisplayMenu.h"
#include <sstream>

int main() {
    Menu menu = Menu();
    menu.loadInfos();
    DisplayMenu displayMenu=DisplayMenu();
    displayMenu.Base();
    return 0;
}
