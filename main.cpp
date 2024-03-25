#include <iostream>
#include "Menu.h"

int main() {
    Menu menu = Menu();
    menu.loadInfos();
    cout << "ola"<<endl;
    menu.waterDeficit();
    return 0;
}