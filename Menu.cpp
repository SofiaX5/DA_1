
#include "Menu.h"
#include <math.h>
#include <algorithm>
#include <map>

/**
 * @brief Loads the information of the reservoirs, stations, cities and pipes.
 * This function calls the functions that load the information of the reservoirs,
 * stations, cities and pipes and stores them in the respective unordered map.
 * @param None
 * @return None
 */
void Menu::loadInfos() {
    Data::loadReservoirs(&graph, &reservoirs);
    Data::loadStations(&graph, &stations);
    Data::loadCities(&graph, &cities);
    Data::loadPipes(&graph);
}

/**
 * @brief Adds a source vertex connected to all of the reservoirs and connects the cities to a target vertex.
 * This function adds a source and a target vertex to the graph and iterates over the vertices that are in the
 * graph. If the vertices represents a reservoir ('R') an edge is added from the source vertex to this reservoir
 * vertex with a weight corresponding to the maximum delivery of the reservoir. If it represents a city ('C') an
 * edge is added from the city vertex to the target vertex with a weight corresponding to the demand of the city.
 * @param g Pointer to the graph.
 * @return None
 */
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

/**
 * @brief Tests and visits a vertex for the Edmonds-Karp algorithm.
 * This function tests if the given vertex 'w' has been visited and if the 'residual' capacity is greater
 * than 0. If 'w' has not been visited and 'residual' is greater than 0 then 'w' is visited, its path is set
 * to the edge 'e' and it is added to the queue 'q'.
 * @param q Reference to the queue of vertices.
 * @param e Pointer to the edge connecting the current vertex to 'w'.
 * @param w Pointer to the vertex to be tested and visited.
 * @param residual The residual capacity associated with the edge 'e'.
 * @return None
 */
template <class T>
void testAndVisit(std::queue< Vertex<T>*> &q, Edge<T> *e, Vertex<T> *w, double residual) {
    if (!w->isVisited() && residual > 0 ) {
        w->setVisited(true);
        w->setPath(e);
        q.push(w);
    }
}

/**
 * @brief Finds an augmenting path in the graph for the Edmonds-Karp algorithm.
 * This function performs a breadth-first search to find an augmenting path
 * from the source ('s') vertex to the target ('t') vertex in the given graph ('g').
 * @param g Pointer to the graph.
 * @param s Pointer to the source vertex.
 * @param t Pointer to the target vertex.
 * @return True if an augmenting path is found and false if it is not.
 */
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

/**
 * @brief Finds the minimum residual capacity in an augmenting path.
 * This function finds the minimum residual capacity in the augmenting
 * path from the source ('s') vertex to the target ('t') vertex.
 * @param s Pointer to the source vertex.
 * @param t Pointer to the target vertex.
 * @return Double with minimum residual capacity in the augmenting path.
 */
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

/**
 * @brief Augments flow in the augmenting path.
 * This function updates the flow in the augmenting path from the source ('s') vertex to the target
 * ('t') vertex by adding or subtracting the value 'f' from the flow of the edges in the path.
 * @param s Pointer to the source vertex.
 * @param t Pointer to the target vertex.
 * @param f Double with the value to augment the flow.
 * @return None
 */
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

/**
 * @brief Computes the maximum flow in the graph using the Edmonds-Karp algorithm.
 * This function computes the maximum flow in the given graph ('g') from the source
 * vertex to the target vertex using the Edmonds-Karp algorithm.
 * @param g Pointer to the graph.
 * @param source String "source".
 * @param target String "target".
 * @return The total flow sent from the source to the target.
 */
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

/**
 * @brief Saves the results of the maximum flow algorithm.
 * This function initializes the results vector with values of (0,0) for each city. Then it
 * computes the maximum flow using the Edmonds-Karp algorithm and finally updates the results
 * vector with the flow and weight values of edges from cities to the target vertex in the graph.
 * @return None
 */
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

/**
 * @brief Determines the numerical value of a city id.
 * This function takes a string 's' representing a city id and determines its numerical
 * value. If the size of the string is 3 it returns the integer value of the last character
 * and if it is not, returns the integer value of the last 2 characters of the string.
 * @param s The string representing the city identifier.
 * @return The numerical value of the city identifier.
 */
int Menu::numCity(string s) {
    if (s.size() == 3)
        return s[2]-'0';
    else
        return (s[2]-'0')*10 + (s[3]-'0');
}

/**
 * @brief Get a pointer to the graph.
 * Getter function that returns a pointer to the graph.
 * @return A pointer to the graph.
 */
Graph<string>* Menu::getGraph() { return &graph; }

/**
 * @brief Get a pointer to the base graph.
 * Getter function that returns a pointer to the base graph.
 * @return A pointer to the base graph.
 */
Graph<string> *Menu::getBaseGraph() { return &baseGraph; }

/**
 * @brief Get a pointer to the auxiliary graph.
 * Getter function that returns a pointer to the auxiliary graph.
 * @return A pointer to the auxiliary graph.
 */
Graph<string> *Menu::getAuxGraph() { return auxGraph; }

/**
 * @brief Get the results vector.
 * Getter function that returns a vector with pairs containing the flow and weight
 * of the city with corresponding index, which are results of the maximum flow algorithm.
 * @return A vector of pairs representing the results of flow and weight.
 */
vector<pair<int, int>> Menu::getResults() { return results; }

/**
 * @brief Get the maximum flow value.
 * Getter function that returns the maximum flow value.
 * @return The maximum flow value.
 */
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
    cout << "Remove pipelines --------------------------" << endl;
    cout << "Affected City: pipe source -> pipe target | Water deficit from original" << endl << endl;

    map<int, vector<pair<string,string>>> mapCities;
    map<int, vector<int>> mapDefic;
    clearAuxGraph();
    for (auto v: baseGraph.getVertexSet()) {
        for (auto e: v->getAdj()) {
            string orig = e->getOrig()->getInfo();
            string dest = e->getDest()->getInfo();

            if (orig != "target" && dest != "target" && orig != "source" && dest != "source") {
                clearAuxGraph();
                copyBaseGraph(&baseGraph, auxGraph);
                removePipeline(orig, dest);

                vector<int> new_res = saveNewResults();
                vector<pair<int, int>> diffs = diffCities(new_res);
                for (auto p: diffs) {
                    mapCities[p.first].push_back(make_pair(orig, dest));
                    mapDefic[p.first].push_back(p.second);
                }
            }
        }
    }

    for (int i = 1; i < 23; i++) {
        cout << "C_" << i << ": " << endl;
        int ind = 0;
        for (pair<string,string> p: mapCities[i]) {
            int def = results[i].first - mapDefic[i][ind];
            if (def != 0)
                cout << p.first << " -> " << p.second << " | Deficit: " << def << endl;
            ind++;
        }
        cout << endl << endl;
    }
}

//costinha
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

//costinha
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

/**
 * flow weight
 * @brief Calculates and shows the water deficit for each city if it is positive.
 * This function initializes an unordered map to store the delivered water amounts for each city. It
 * iterates through the results vector and calculates the deficit for each city by subtracting the flow
 * from the weight. If the deficit is positive it shows a message indicating the deficit for that city.
 * @return None
 */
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

//costinha
template <class T>
bool isCycle(Vertex<T> *s, Vertex<T> *t){
    if (s == t) return true;
    while (s->getPath() != nullptr && s->getInfo()[0] != 'R'){
        if (s->getPath()->getOrig() == t) return true;
        s = s->getPath()->getOrig();
    }
    return false;
}

//costinha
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

//costinha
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

