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
    vector<int> results;
public:
    string checkCity(string s);
    string checkReservoir(string s);
    string checkStation(string s);
    void loadInfos();
    double edmondsKarp(Graph<string> *g,string source, string target, double maxV = INT16_MAX);
    double avgDiffereceFlowCapacity(int& maxDiff);

    void copyBaseGraph(Graph<string> *g);
    void removeReservoirOrStation(string code);
    void removePipeline(string codeSour, string codeDest);
    
    Graph<string>* getGraph();
};


#endif //PROJETO1_MENU_H
