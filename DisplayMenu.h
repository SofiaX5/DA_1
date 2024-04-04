//
// Created by Alexandre on 19/03/2024.
//

#ifndef PROJETO1_DISPLAYMENU_H
#define PROJETO1_DISPLAYMENU_H
#include "Menu.h"


class DisplayMenu {
public:
    Menu menu;
public:

    void Base();
    void MaxFlow();
    void Changes();
        void changeReservoir();
        void changeStation();
        void changePipe();

    void BalancedDistribution();
};


#endif //PROJETO1_DISPLAYMENU_H
