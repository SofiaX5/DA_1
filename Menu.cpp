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


template <class T>
void testAndVisit(std::queue< Vertex<T>*> &q, Edge<T> *e, Vertex<T> *w, double residual) {
    if (!w->isVisited() && residual > 0) {
        w->setVisited(true);
        w->setPath(e);
        q.push(w);
    }
}

template <class T>
bool findAugmentingPath(Graph<T> *g, Vertex<T> *s, Vertex<T> *t) {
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
            if (e->getDest() != t && e->getDest()->getInfo()[0] != 'P') continue;
            testAndVisit(q, e, e->getDest(), e->getWeight() - e->getFlow());
        }
        for(auto e: v->getIncoming()) {
            if (e->getOrig() != t && e->getOrig()->getInfo()[0] != 'P') continue;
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

double Menu::edmondsKarp(Graph<string> *g, string target) {
    double total = 0;
    int cityDemand = cities.find(target)->second.getDemand();
    Vertex<string>* t = g->findVertex(target);
    for (Vertex<string> *s : g->getVertexSet()){
        if (s->getInfo()[0] == 'R') {                   // To confirm that it is a Reservoir
            while (s->getDist() > 0 && findAugmentingPath(g, s, t)) {
                double f = findMinResidualAlongPath(s, t);
                if (s->getDist() - f < 0){
                    total += s->getDist();
                    s->setDist(0);
                    augmentFlowAlongPath(s, t, s->getDist());
                    break;
                }else if (total + f > cityDemand){
                    augmentFlowAlongPath(s, t, cityDemand - total);
                    return cityDemand;
                }
                total += f;
                s->setDist(s->getDist() - f);
                augmentFlowAlongPath(s, t, f);
            }
        }
    }
    return total;
}


Graph<string>* Menu::getGraph() { return &graph; }

Graph<string> *Menu::getBaseGraph() { return &baseGraph; }

Graph<string> *Menu::getAuxGraph() { return &auxGraph; }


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


void Menu::copyBaseGraph(Graph<string> *base, Graph<string> *g) {
    for (auto vertex: base->getVertexSet())      // 1º Copy all vertexs
        g->addVertex(vertex->getInfo());

    for (auto vertex: base->getVertexSet())
        for (auto edge: vertex->getAdj())       // 2º Copy outgoing edges
            g->addEdge(edge->getOrig()->getInfo(), edge->getDest()->getInfo(), edge->getWeight());

    for (auto vert: g->getVertexSet())
        if (vert->getInfo()[0] == 'R')
            vert->setDist(reservoirs.find(vert->getInfo())->second.getMaxDelivery());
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

    for (auto vert: g->getVertexSet())
        if (vert->getInfo()[0] == 'R')
            vert->setDist(reservoirs.find(vert->getInfo())->second.getMaxDelivery());
}


void Menu::removeReservoirOrStation(string code) {
    Vertex<string>* vertex = auxGraph.findVertex(code);
    for (auto inc: vertex->getIncoming()) {     // Removing incoming edges
        string codeSour = inc->getDest()->getInfo();
        auxGraph.removeEdge(codeSour, code);
    }
    auxGraph.removeVertex(code);    // Removing outgoing edges and vertex
}

void Menu::removePipeline(string codeSour, string codeSour) {
    auxGraph.removeEdge(codeSour, codeDest);
}

void Menu::Diff(vector<int> vect) {
    bool first = true;
    for (int i = 0; i < 23; i++) {
        if (results[i] != vect[i]) {
            if (first) {
                first = false;
                cout << "City: before -> after " << endl;
            }
            cout <<  "C_" << i << ": " << results[i] << " -> " << vect[i] << endl;
        }
    }
    if (first)
        cout << "No city is affected!" << endl;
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
