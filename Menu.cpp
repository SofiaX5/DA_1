//
// Created by Alexandre on 07/03/2024.
//

#include "Menu.h"

void Menu::loadInfos() {
    Data::loadReservoirs(&graph, &reservoirs);
    Data::loadStations(&graph, &stations);
    Data::loadCities(&graph, &cities);
    Data::loadPipes(&graph);

}