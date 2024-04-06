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
    unordered_map<string, Reservoir> reservoirs;
    unordered_map<string, Station> stations;
    unordered_map<string, City> cities;
    vector<pair<int,int>> results; int maxFlox;

public:
    void loadInfos();
    void addSuper(Graph<string> *g);
    double edmondsKarp(Graph<string> *g,string source, string target);

    void saveResults();
    int numCity (string s);

    Graph<string>* getGraph();
    Graph<string>* getBaseGraph();
    vector<pair<int,int>> getResults();
    int getMaxFlow();

    string checkCity(string s);
    string checkReservoir(string s);
    string checkStation(string s);
    string checkVertex(string s);
    bool checkPipeline(string s1, string s2);

    void clearFlowGraph();
    void copyGraph(Graph<string> *base, Graph<string> *g);
    void removeReservoirOrStation(string code);
    void addReservoirOrStation(string code);
    void removePipeline(string codeSour, string codeDest);
    void addPipeline(string codeSour, string codeDest);
    void restore(vector<string> v);
    vector<int> saveNewResults();
    vector<pair<int, int>> diffCities(vector<int> vect);
    void diffRmStation();
    void diffRmPipe();

    double avgDiffereceFlowCapacity(int& maxDiff);
    double varianceOfDifferences();
    void balance();
    pair<double,int> reweightEdge(string source, string target, int flow);

    void waterDeficit();
};


#endif //PROJETO1_MENU_H
