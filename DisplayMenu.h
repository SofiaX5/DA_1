//
// Created by Alexandre on 19/03/2024.
//

#ifndef PROJETO1_DISPLAYMENU_H
#define PROJETO1_DISPLAYMENU_H
#include "Menu.h"


class DisplayMenu {
private:
    Menu menu;
    bool newNetwork;
    vector<string> removedCodes;

public:
    void OpenMenu();
    int CloseMenu();

    void Base();
    void MaxFlow();
        void MaxFlowCity();
        void MaxFlowAll();
    void CitiesLack();
    void Balance();
    void ListAffected();
    void Changes();
        void changeReservoir();
        void changeStation();
        void changePipe();
        void askContinue();
        void displayAffected();
};


#endif //PROJETO1_DISPLAYMENU_H
