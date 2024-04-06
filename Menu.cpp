//
// Created by Alexandre on 07/03/2024.
//

#include "Menu.h"
#include <math.h>
#include <algorithm>
#include <map>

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
    if (!w->isVisited() && residual > 0 ) {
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

void Menu::clearFlowGraph() {
    for (auto v: graph.getVertexSet())
        for (auto e: v->getAdj())
            e->setFlow(0);
}


void Menu::copyGraph(Graph<string> *base, Graph<string> *g) {
    for (auto vertex: base->getVertexSet())      // 1º Copy all vertexs
        g->addVertex(vertex->getInfo());

    for (auto vertex: base->getVertexSet())
        for (auto edge: vertex->getAdj())       // 2º Copy outgoing edges
            g->addEdge(edge->getOrig()->getInfo(), edge->getDest()->getInfo(), edge->getWeight());
}

void Menu::removeReservoirOrStation(string code) {
    Vertex<string>* vertex = graph.findVertex(code);
    for (auto inc: vertex->getIncoming()) {     // Removing incoming edges
        string codeSour = inc->getDest()->getInfo();
        graph.removeEdge(codeSour, code);
    }
    graph.removeVertex(code);    // Removing outgoing edges and vertex
}

void Menu::addReservoirOrStation(string code) {
    graph.addVertex(code);
    Vertex<string>* baseV = baseGraph.findVertex(code);

    for (auto inc: baseV->getIncoming())
        graph.addEdge(inc->getOrig()->getInfo(), inc->getDest()->getInfo(), inc->getWeight());

    for (auto adj: baseV->getAdj())
        graph.addEdge(adj->getOrig()->getInfo(), adj->getDest()->getInfo(), adj->getWeight());
}

void Menu::removePipeline(string codeSour, string codeDest) {
    graph.removeEdge(codeSour, codeDest);
}

void Menu::addPipeline(string codeSour, string codeDest) {
    Vertex<string>* v = baseGraph.findVertex(codeSour);
    for (auto e: v->getAdj())
        if (e->getDest()->getInfo() == codeDest)
            graph.addEdge(codeSour, codeDest, e->getWeight());
}

void Menu::restore(vector<string> v) {
    for (string c: v)
        if (c.size() < 5) graph.addVertex(c);

    for (string code: v) {
        if (code.size() < 5) {
            Vertex<string>* baseV = baseGraph.findVertex(code);
            for (auto inc: baseV->getIncoming())
                graph.addEdge(inc->getOrig()->getInfo(), inc->getDest()->getInfo(), inc->getWeight());
            for (auto adj: baseV->getAdj())
                graph.addEdge(adj->getOrig()->getInfo(), adj->getDest()->getInfo(), adj->getWeight());
        }
        else {
            size_t pos = code.find("->");
            addPipeline(code.substr(0, pos), code.substr(pos + 2));
        }
    }
}


vector<int> Menu::saveNewResults() {
    vector<int> new_res;
    for (int i = 0; i < 23; i++) new_res.push_back(results[i].first);
    clearFlowGraph();
    edmondsKarp(&graph, "source", "target");
    for (Vertex<string> *v : graph.getVertexSet()){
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

        removeReservoirOrStation(s->first);

        vector<int> new_res = saveNewResults();
        vector<pair<int, int>> diffs = diffCities(new_res);
        if (diffs.empty())
            cout << "No city is affected!" << endl;
        for (pair<int, int> p: diffs) {
            int i = p.first;
            cout <<  "C_" << i << ": " << getResults()[i].first << " -> " << p.second << " || " << getResults()[i].second << endl;
        }

        addReservoirOrStation(s->first);
        cout << endl;
    }
}

void Menu::diffRmPipe() {
    cout << "Remove pipelines --------------------------" << endl;
    cout << "Affected City: pipe source -> pipe target " << endl << endl;

    map<int, vector<pair<string,string>>> mapCities;
    for (auto v: baseGraph.getVertexSet()) {
        for (auto e: v->getAdj()) {
            string orig = e->getOrig()->getInfo();
            string dest = e->getDest()->getInfo();

            if (orig != "target" && dest != "target" && orig != "source" && dest != "source") {
                removePipeline(orig, dest);

                vector<int> new_res = saveNewResults();
                vector<pair<int, int>> diffs = diffCities(new_res);
                for (auto p: diffs) {
                    mapCities[p.first].push_back(make_pair(orig, dest));
                }
                addPipeline(orig, dest);
            }
        }
    }

    for (int i = 1; i < 23; i++) {
        cout << "C_" << i << ": ";
        bool first = true;
        for (pair<string,string> p: mapCities[i]) {
            if (first) {
                first = false;
                cout << p.first << " -> " << p.second;
            }
            else
                cout << " | "<< p.first << " -> " << p.second;
        }
        cout << endl << endl;
    }
}


double Menu::avgDiffereceFlowCapacity(int& maxDiff){
    double total = 0;
    int c = 0;
    for(auto v : graph.getVertexSet()){
        for (auto e : v->getAdj()){
            if (v->getInfo() == "source" || e->getDest()->getInfo() == "target") continue;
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
            if (v->getInfo() == "source" || e->getDest()->getInfo() == "target") continue;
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

template <class T>
bool isCycle(Vertex<T> *s, Vertex<T> *t){
    if (s == t) return true;
    while (s->getPath() != nullptr && s->getInfo()[0] != 'R'){
        if (s->getPath()->getOrig() == t) return true;
        s = s->getPath()->getOrig();
    }
    return false;
}

pair<double,int> Menu::reweightEdge(string source, string target, int flow){
    for (auto v : graph.getVertexSet()){
        v->setVisited(false);
        v->setPath(nullptr);
        v->setCombin({0,0});
    }
    auto s = graph.findVertex(source);
    s->setVisited(true);
    s->setCombin({flow, 0});
    std::queue<Vertex<string> *> q;
    q.push(s);
    while(!q.empty()) {
        auto v = q.front();
        q.pop();
        for(auto e: v->getAdj()) {
            auto w = e->getDest();
            double residual = e->getWeight() - e->getFlow();
            if (residual > 0 && !isCycle(v,w) && (w->getInfo() == target || (w->getInfo()[0] == 'P'))){
                if (!w->isVisited()){
                    w->setVisited(true);
                    w->setPath(e);
                    w->setCombin({min(v->getCombin().first,residual),v->getCombin().second+1});
                    q.push(w);
                }else{
                    int newV = min(v->getCombin().first,residual) * (v->getCombin().second+1);
                    int lastV = w->getCombin().first * w->getCombin().second;
                    if (newV > lastV){
                        w->setCombin({min(e->getOrig()->getCombin().first,residual),e->getOrig()->getCombin().second+1});
                        w->setPath(e);
                        q.push(w);
                    }
                }
            }
        }
    }
    auto v = graph.findVertex(target);
    return v->getCombin();
}
void Menu::balance(){
    for (auto v : graph.getVertexSet()){
        for (auto e : v->getAdj()){
            auto k = reweightEdge(v->getInfo(),e->getDest()->getInfo(),e->getFlow());
            if (k.first*k.second > e->getFlow()){
                augmentFlowAlongPath(v,e->getDest(),k.first);
                e->setFlow(0);
            }
        }
    }
}

