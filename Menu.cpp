//
// Created by Alexandre on 07/03/2024.
//

#include "Menu.h"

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
    for (auto v : g->getVertexSet()) {
        for (auto e: v->getAdj()) {
            e->setFlow(0);
        }
    }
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


void Menu::waterDeficit() {
    unordered_map<string, double> delivered;
    for(const auto &city: cities) {
        delivered[city.first]=0.0;
    }
    for(Vertex<string> *v: graph.getVertexSet()) {
        if (v->getInfo()[0] == 'C') {
            delivered[v->getInfo()]=edmondsKarp(&graph, v->getInfo());
        }
    }
    for(const auto &city: cities) {
        double deficit = city.second.getDemand()-delivered[city.first];
        if (deficit > 0) {
            cout<<city.first<<" deficit of: "<< deficit <<" m3/sec"<<endl;
        }
    }
}

unordered_map<string, City> Menu::getCities() {
    return cities;
}

Graph<string>* Menu::getGraph() {
    return &graph;
}

unordered_map<string, Reservoir> Menu::getReservoir() {
    return reservoirs;
}
