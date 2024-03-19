//
// Created by Alexandre on 07/03/2024.
//

#ifndef PROJETO1_MENU_H
#define PROJETO1_MENU_H
#include "Data.h"

class Menu {
public:
    Graph<string> graph;
    Graph<string> auxGraph;
    unordered_map<string, Reservoir> reservoirs;
    unordered_map<string, Station> stations;
    unordered_map<string, City> cities;
public:
    void loadInfos();
    double edmondsKarp(Graph<string> *g, string target);
    void copyBaseGraph(Graph<string> *g);
    void removeReservoirOrStation(string code);
    void removePipeline(string codeSour, string codeDest);
};


#endif //PROJETO1_MENU_H
