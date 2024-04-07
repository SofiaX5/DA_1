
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

    void balance();
    void reweightEdge(Vertex<string> *s, int flow);
    double avgDiffereceFlowCapacity(int& maxDiff);
    double varianceOfDifferences();

    Graph<string>* getGraph();
    Graph<string>* getBaseGraph();
    vector<pair<int,int>> getResults();
    unordered_map<string, City> getCities();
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
    void saveResults();

    vector<pair<int, int>> diffCities(vector<int> vect);
    void diffRmStation();
    void diffRmPipe();

    int numCity (string s);

    void waterDeficit();
};


#endif //PROJETO1_MENU_H
