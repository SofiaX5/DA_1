//
// Created by Alexandre on 07/03/2024.
//

#ifndef PROJETO1_MENU_H
#define PROJETO1_MENU_H
#include "Data.h"

class Menu {
public:
    Graph<string> graph;
    unordered_map<string, Reservoir> reservoirs;
    unordered_map<string, Station> stations;
    unordered_map<string, City> cities;
public:
    void loadInfos();
    double edmondsKarp(Graph<string> *g, string target);
    void waterDeficit();
    unordered_map<string, City> getCities();
    Graph<string>* getGraph();
    unordered_map<string, Reservoir> getReservoir();
};


#endif //PROJETO1_MENU_H
