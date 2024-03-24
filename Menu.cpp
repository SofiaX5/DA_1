//
// Created by Alexandre on 07/03/2024.
//

#include "Menu.h"
#include <algorithm>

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
            if (e->getDest() != t && e->getDest()->getInfo()[0] != 'P') continue;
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
    Vertex<string>* t = g->findVertex(target);
    for (Vertex<string> *s : g->getVertexSet()){
        if (s->getInfo()[0] == 'R'){                   // To confirm that it is a Reservoir
            while(findAugmentingPath(g, s, t) ) {
                double f = findMinResidualAlongPath(s, t);
                total += f;
                augmentFlowAlongPath(s, t, f);
            }
        }
    }
    return total;
}

bool Menu::needEdmonds(Graph<string> *g, string s) {
    for (auto v : g->getVertexSet())
        v->setVisited(false);

    queue<pair<Vertex<string>*,int>> q;
    auto sVert = g->findVertex(s);
    sVert->setVisited(true);
    for (auto & edge : sVert->getAdj())  {
        auto dest = edge->getDest();
        int flow = edge->getFlow();
        q.push(make_pair(dest, flow));
        dest->setVisited(true);
    }

    while (!q.empty()) {
        auto pair = q.front(); q.pop();
        auto v = pair.first; int flow = pair.second;

        for (auto & adj : v->getAdj()) {
            auto w = adj->getDest();
            int flow2 = adj->getFlow();
            int newFlow = min(flow, flow2);
            if (!w->isVisited() && w->getInfo()[0] == 'P') {
                //int newFlow = flow - subFlow;
                q.push(make_pair(w, newFlow));
                w->setVisited(true);
            }

            //cout << adj->getOrig()->getInfo() << " to " << adj->getDest()->getInfo() << ": " << adj->getFlow() << endl;

            if (!w->isVisited() && w->getInfo()[0] == 'C') {
                cout << w->getInfo() << " - " << newFlow << endl;   // ou flow
            }


        }
    }
    return true;
}


Graph<string>* Menu::getGraph(){
    return &graph;
}

string Menu::checkCity(string s){
    auto k = cities.find(s);
    if (k != nullptr) return s;
    for (auto pair : cities){
        if (pair.second.getName() == s) return pair.first;
    }
    return "";
}

string Menu::checkReservoir(string s){
    auto k = reservoirs.find(s);
    if (k != nullptr) return s;
    for (auto pair : reservoirs){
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


void Menu::copyBaseGraph(Graph<string> *g) {
    for (auto vertex: graph.getVertexSet())      // 1º Copy all vertexs
        g->addVertex(vertex->getInfo());

    for (auto vertex: graph.getVertexSet())
        for (auto edge: vertex->getAdj())       // 2º Copy outgoing edges
            g->addEdge(edge->getOrig()->getInfo(), edge->getDest()->getInfo(), edge->getWeight());
}

void Menu::removeReservoirOrStation(string code) {
    Vertex<string>* vertex = auxGraph.findVertex(code);
    for (auto inc: vertex->getIncoming()) {     // Removing incoming edges
        string codeSour = inc->getDest()->getInfo();
        auxGraph.removeEdge(codeSour, code);
    }
    auxGraph.removeVertex(code);    // Removing outgoing edges and vertex
}

void Menu::removePipeline(string codeSour, string codeDest) {
    auxGraph.removeEdge(codeSour, codeDest);
}
