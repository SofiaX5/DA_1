//
// Created by Alexandre on 07/03/2024.
//

#include "Menu.h"
#include <math.h>

void Menu::loadInfos() {
    Data::loadReservoirs(&graph, &reservoirs);
    Data::loadStations(&graph, &stations);
    Data::loadCities(&graph, &cities);
    Data::loadPipes(&graph);
}

void Menu::addSuper(Graph<string> *g) {
    g->addVertex("source");
    g->addVertex("target");
    for (Vertex<string> *v : g->getVertexSet()){
        if (v->getInfo()[0] == 'R'){
            g->addEdge("source",v->getInfo(),reservoirs.find(v->getInfo())->second.getMaxDelivery());
        }
        else if (v->getInfo()[0] == 'C'){
            g->addEdge(v->getInfo(),"target",cities.find(v->getInfo())->second.getDemand());
        }
    }
}

template <class T>
void testAndVisit(std::queue< Vertex<T>*> &q, Edge<T> *e, Vertex<T> *w, double residual) {
    if (!w->isVisited() && residual > 0 && !(w->getInfo()[0] == 'R' && e->getOrig()->getInfo() != "source")) {
        w->setVisited(true);
        w->setPath(e);
        q.push(w);
    }
}

template <class T>
bool findAugmentingPath(Graph<T> *g, Vertex<T> *s, Vertex<T> *t) {
    bool Fc = false;
    bool Fr = false;
    for(auto v : g->getVertexSet()) {
        v->setVisited(false);
    }
    s->setVisited(true);
    std::queue<Vertex<T> *> q;
    q.push(s);
    while(! q.empty() && ! t->isVisited()) {
        auto v = q.front();
        q.pop();
        for(auto e: v->getAdj()) {
            testAndVisit(q, e, e->getDest(), e->getWeight() - e->getFlow());
        }
        for(auto e: v->getIncoming()) {
            testAndVisit(q, e, e->getOrig(), e->getFlow());
        }

    }
    return t->isVisited();
}

template <class T>
double findMinResidualAlongPath(Vertex<T> *s, Vertex<T> *t) {
    double f = INF;
    for (auto v = t; v != s; ) {
        auto e = v->getPath();
        if (e->getDest() == v) {
            f = std::min(f, e->getWeight() - e->getFlow());
            v = e->getOrig();
        }
        else {
            f = std::min(f, e->getFlow());
            v = e->getDest();
        }
    }
    return f;
}

template <class T>
void augmentFlowAlongPath(Vertex<T> *s, Vertex<T> *t, double f) {
    for (auto v = t; v != s; ) {
        auto e = v->getPath();
        double flow = e->getFlow();
        if (e->getDest() == v) {
            e->setFlow(flow + f);
            v = e->getOrig();
        }
        else {
            e->setFlow(flow - f);
            v = e->getDest();
        }
    }
}

double Menu::edmondsKarp(Graph<string> *g,string source, string target){
    double total = 0;
    Vertex<string>* t = g->findVertex(target);
    Vertex<string>* s = g->findVertex(source);
    while(findAugmentingPath(g, s, t)) {
        double f = findMinResidualAlongPath(s, t);
        total += f;
        augmentFlowAlongPath(s, t, f);
    }
    return total;
}


void Menu::saveResults() {
    for (int i = 0; i < 23; i++) results.push_back(make_pair(0,0));
    maxFlox = edmondsKarp(&graph, "source", "target");

    for (Vertex<string> *v : graph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            for(auto e: v->getAdj()){
                if (e->getDest()->getInfo() == "target"){
                    int index = numCity(v->getInfo());
                    results[index] = make_pair(e->getFlow(), e->getWeight());
                }
            }
        }
    }
}

int Menu::numCity(string s) {
    if (s.size() == 3)
        return s[2]-'0';
    else
        return (s[2]-'0')*10 + (s[3]-'0');
}


Graph<string>* Menu::getGraph() { return &graph; }

Graph<string> *Menu::getBaseGraph() { return &baseGraph; }

Graph<string> *Menu::getAuxGraph() { return auxGraph; }

vector<pair<int, int>> Menu::getResults() { return results; }

int Menu::getMaxFlow() { return maxFlox; }


string Menu::checkCity(string s){
    auto k = cities.find(s);
    if (k != nullptr) return s;
    for (auto pair : cities) {
        if (pair.second.getName() == s) return pair.first;
    }
    return "";
}

string Menu::checkReservoir(string s){
    auto k = reservoirs.find(s);
    if (k != nullptr) return s;
    for (auto pair : reservoirs) {
        if (pair.second.getName() == s) return pair.first;
    }
    return "";
}

string Menu::checkStation(string s){
    auto k = stations.find(s);
    if (k != nullptr) return s;
    string concat = "PS_" + s;
    k = stations.find(concat);
    if (k != nullptr) return s;
    return "";
}

string Menu::checkVertex(string s) {
    string v = checkCity(s);
    if (!v.empty()) return v;

    v = checkReservoir(s);
    if (!v.empty()) return v;

    v = checkStation(s);
    if (!v.empty()) return v;

    return "";
}

bool Menu::checkPipeline(string s1, string s2) {
    if (checkVertex(s1).empty() || checkVertex(s2).empty())
        return false;

    auto v1 = graph.findVertex(s1);
    for (auto adj: v1->getAdj())
        if (adj->getDest()->getInfo() == s2)
            return true;

    return false;
}


void Menu::clearAuxGraph() {
    auxGraph = new Graph<string>();
}

void Menu::copyBaseGraph(Graph<string> *base, Graph<string> *g) {
    for (auto vertex: base->getVertexSet())      // 1º Copy all vertexs
        g->addVertex(vertex->getInfo());

    for (auto vertex: base->getVertexSet())
        for (auto edge: vertex->getAdj())       // 2º Copy outgoing edges
            g->addEdge(edge->getOrig()->getInfo(), edge->getDest()->getInfo(), edge->getWeight());
}

void Menu::copyBaseGraphVec(Graph<string> *g, vector<string> v) {
    for (auto vertex: graph.getVertexSet())      // 1º Copy all vertexs
        if (find(v.begin(), v.end(), vertex->getInfo()) != v.end())
            g->addVertex(vertex->getInfo());

    for (auto vertex: graph.getVertexSet())
        if (find(v.begin(), v.end(), vertex->getInfo()) != v.end())
            for (auto edge: vertex->getAdj())       // 2º Copy outgoing edges
                if (find(v.begin(), v.end(), edge->getDest()->getInfo()) != v.end())
                    g->addEdge(edge->getOrig()->getInfo(), edge->getDest()->getInfo(), edge->getWeight());
}

void Menu::removeReservoirOrStation(string code) {
    Vertex<string>* vertex = auxGraph->findVertex(code);
    for (auto inc: vertex->getIncoming()) {     // Removing incoming edges
        string codeSour = inc->getDest()->getInfo();
        auxGraph->removeEdge(codeSour, code);
    }
    auxGraph->removeVertex(code);    // Removing outgoing edges and vertex
}

void Menu::removePipeline(string codeSour, string codeDest) {
    auxGraph->removeEdge(codeSour, codeDest);
}

vector<int> Menu::saveNewResults() {
    vector<int> new_res;
    for (int i = 0; i < 23; i++) new_res.push_back(results[i].first);
    edmondsKarp(auxGraph, "source", "target");
    for (Vertex<string> *v : auxGraph->getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            for(auto e: v->getAdj()){
                if (e->getDest()->getInfo() == "target"){
                    int index = numCity(v->getInfo());
                    new_res[index] = e->getFlow();
                }
            }
        }
    }
    return new_res;
}

vector<pair<int, int>> Menu::diffCities(vector<int> vect) {
    vector<pair<int, int>> affected;
    for (int i = 1; i < 23; i++)
        if (results[i].first != vect[i])
            affected.push_back(make_pair(i,vect[i]));

    return affected;
}


void Menu::diffRmStation() {
    cout << "Remove pumping station -----------" << endl;
    cout << "City: before -> after || demand" << endl << endl;

    for (int ind = 1; ind < stations.size()+1; ind++) {
        // Tentar encontrar a estação com a chave construída
        auto s = stations.find("PS_" + to_string(ind));
        cout << s->first << " -----------------------------" << endl;

        clearAuxGraph();
        copyBaseGraph(&baseGraph, auxGraph);
        removeReservoirOrStation(s->first);

        vector<int> new_res = saveNewResults();
        vector<pair<int, int>> diffs = diffCities(new_res);
        if (diffs.empty())
            cout << "No city is affected!" << endl;
        for (pair<int, int> p: diffs) {
            int i = p.first;
            cout <<  "C_" << i << ": " << getResults()[i].first << " -> " << p.second << " || " << getResults()[i].second << endl;
        }
        cout << endl;
    }
}

void Menu::diffRmPipe() {
    for (auto v: baseGraph.getVertexSet()) {
        
    }
}


double Menu::avgDiffereceFlowCapacity(int& maxDiff){
    int total = 0;
    int c = 0;
    for(auto v : graph.getVertexSet()){
        for (auto e : v->getAdj()){
            int d = e->getWeight() - e->getFlow();
            maxDiff = max(maxDiff,d);
            total += d;
            c++;
        }
    }
    return total / c;
}
double Menu::varianceOfDifferences(){
    int maxDiff = 0;
    int c = 0;
    int total = 0;
    double avg = avgDiffereceFlowCapacity(maxDiff);
    for(auto v : graph.getVertexSet()){
        for (auto e : v->getAdj()){
            int d = e->getWeight() - e->getFlow();
            total += (d-avg)*(d-avg);
            c++;
        }
    }
    return sqrt(total/(c-1));
}

void Menu::waterDeficit() {
    unordered_map<string, double> delivered;
    for(const auto &city: cities) {
        delivered[city.first]=0.0;
    }
    int i=1;
    while (i < results.size()) {
            double deficit = results[i].second - results[i].first;
            if (deficit > 0) {
                cout << "C_" << i << " deficit of: " << deficit << " m3/sec" << endl;
            }
            i++;
    }
}