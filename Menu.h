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
    double edmondsKarp(Graph<string> *g, string target);

    void copyBaseGraph(Graph<string> *g);
    void copyBaseGraphVec(Graph<string> *g, vector<string> v);
    void removeReservoirOrStation(string code);
    void removePipeline(string codeSour, string codeDest);

    void showChanges(vector<int> prev);
    double avgDiffereceFlowCapacity(int& maxDiff);
    double varianceOfDifferences();
    Graph<string>* getGraph();

    void Diff(vector<int> orig, vector<int> vect);
};


#endif //PROJETO1_MENU_H
