//
// Created by Alexandre on 07/03/2024.
//

#ifndef PROJETO1_MENU_H
#define PROJETO1_MENU_H
#include "Data.h"

class Menu {
private:
    Graph<string> graph;
    Graph<string> baseGraph;
    Graph<string> auxGraph;
    unordered_map<string, Reservoir> reservoirs;
    unordered_map<string, Station> stations;
    unordered_map<string, City> cities;
    vector<int> results;

public:
    void loadInfos();
    double edmondsKarp(Graph<string> *g,string source, string target);
    void saveResults();

    Graph<string>* getGraph();
    Graph<string>* getBaseGraph();
    Graph<string>* getAuxGraph();

    string checkCity(string s);
    string checkReservoir(string s);
    string checkStation(string s);
    string checkVertex(string s);
    bool checkPipeline(string s1, string s2);

    void copyBaseGraph(Graph<string> *base, Graph<string> *g);
    void copyBaseGraphVec(Graph<string> *g, vector<string> v);
    void removeReservoirOrStation(string code);
    void removePipeline(string codeSour, string codeDest);
    void Diff(vector<int> vect);

    double avgDiffereceFlowCapacity(int& maxDiff);
    double varianceOfDifferences();
};


#endif //PROJETO1_MENU_H
