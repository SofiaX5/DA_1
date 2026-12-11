
#include "Menu.h"
#include <math.h>
#include <algorithm>
#include <map>

/**
 * @brief Loads the information of the reservoirs, stations, cities and pipes.
 * This function calls the functions that load the information of the reservoirs,
 * stations, cities and pipes and stores them in the respective unordered map.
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
 * @details Complexity O(V), V: number of vertices.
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

        if(v->isRemoved()) {
            continue;
        }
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
 * @details Complexity O(V * E^2), V: number of vertices, E: number of edges.
 */
double Menu::edmondsKarp(Graph<string> *g,string source, string target){
    double total = 0; clearFlowGraph();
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
 * @details Complexity O(V * E^2), V: number of vertices, E: number of vertices.
 */
void Menu::saveResults() {
    for (int i = 0; i < cities.size()+1; i++) results.push_back(make_pair(0,0));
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
 * @details Complexity O(1).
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
 * @details Complexity O(1).
 */
Graph<string>* Menu::getGraph() { return &graph; }

/**
 * @brief Get a pointer to the base graph.
 * Getter function that returns a pointer to the base graph.
 * @return A pointer to the base graph.
 * @details Complexity O(1).
 */
Graph<string> *Menu::getBaseGraph() { return &baseGraph; }

/**
 * @brief Get the results vector.
 * Getter function that returns a vector with pairs containing the flow and weight
 * of the city with corresponding index, which are results of the maximum flow algorithm.
 * @return A vector of pairs representing the results of flow and weight.
 * @details Complexity O(1).
 */
vector<pair<int, int>> Menu::getResults() { return results; }

/**
 * @brief Get the maximum flow value.
 * Getter function that returns the maximum flow value.
 * @return The maximum flow value.
 * @details Complexity O(1).
 */
int Menu::getMaxFlow() { return maxFlox; }
/**
 * @brief Get the cities map
 * Getter function that returns the mapping between the code of the city and his structure.
 * @return The cities map
 * @details Complexity O(1).
 */
unordered_map<string, City> Menu::getCities(){
    return cities;
}

/**
 * @brief Check if a city exists.
 * This function searches for the city by its code and by its name. If the city is
 * found it returns the city code. If it isn't, it returns an empty string.
 * @param s String with either the city code or name to be checked.
 * @return Returns a string with the city's code if the city is found and an empty
 * string ("") if it isn't.
 * @details Complexity O(C), C: number of cities.
 */
string Menu::checkCity(string s){
    auto k = cities.find(s);
    if (k != cities.end()) return s;
    for (auto pair : cities) {
        if (pair.second.getName() == s) return pair.first;
    }
    return "";
}

/**
 * @brief Check if a reservoir exists.
 * This function searches for the reservoir by its code and by its name. If the reservoir is
 * found it returns the reservoir code. If it isn't, it returns an empty string.
 * @param s String with either the reservoir code or name to be checked.
 * @return Returns a string with the reservoir's code if the reservoir is found and an empty
 * string ("") if it isn't.
 * @details Complexity O(R), R: number of reservoirs.
 */
string Menu::checkReservoir(string s){
    auto k = reservoirs.find(s);
    if (k != reservoirs.end()) return s;
    for (auto pair : reservoirs) {
        if (pair.second.getName() == s) return pair.first;
    }
    return "";
}

/**
 * @brief Checks if a station exists.
 * This function searches for the station by its code. If the station is found it returns
 * the station code. If it isn't, it returns an empty string.
 * @param s The string with the station code.
 * @return Returns the string with the station code if the station is found and an empty
 * string ("") if it isn't.
 * @details Complexity O(S), S: number of stations.
 */
string Menu::checkStation(string s){
    auto k = stations.find(s);
    if (k != stations.end()) return s;
    return "";
}

/**
 * @brief Checks if a vertex exists.
 * This function checks if a given string has the code of a city, reservoir or station (or name of the city and reservoir).
 * If the string is any of them it returns the corresponding code. If it isn't, it returns an empty string.
 * @param s The string with either a city code, city name, reservoir code, reservoir name or station code.
 * @return If the string is a city, reservoir, or station returns the corresponding code. If it isn't
 * returns an empty string.
 * @details Complexity O(C + R + S), C: number of cities, S: number of stations, R: number of reservoirs.
 */
string Menu::checkVertex(string s) {
    string v = checkCity(s);
    if (!v.empty()) return v;
    v = checkReservoir(s);
    if (!v.empty()) return v;
    v = checkStation(s);
    if (!v.empty()) return v;
    return "";
}

/**
 * @brief Checks if a pipeline exists.
 * This function checks if there is a pipeline between two given vertices (cities, reservoirs or stations).
 * It verifies if both vertices exist in the graph and then checks if there is an edge between them.
 * @param s1 String with the code of the first vertex.
 * @param s2 String with the code of the second vertex.
 * @return True if exists a pipeline between the two vertices and false if it doesn't exist.
 */
bool Menu::checkPipeline(string s1, string s2) {
    if (checkVertex(s1).empty() || checkVertex(s2).empty())
        return false;
    auto v1 = graph.findVertex(s1);
    for (auto adj: v1->getAdj())
        if (adj->getDest()->getInfo() == s2)
            return true;
    return false;
}

/**
 * @brief Clears the flow of the graph.
 * This function puts the value of the flow of all edges in the graph to zero. It goes through
 * all vertices in the graph and sets the flow of each outgoing edge to zero.
 * @return none
 * @details Complexity O(E), E: number of edges.
 */
void Menu::clearFlowGraph() {
    for (auto v: graph.getVertexSet())
        for (auto e: v->getAdj())
            e->setFlow(0);
}

/**
 * @brief Copies a graph.
 * This function copies all vertices and edges from the base graph to the target graph.
 * @param base Pointer to the base graph to copy from.
 * @param g Pointer to the target graph to copy to.
 * @return none
 * @details Complexity O(V + E), E: number of edges, V: number of vertices.
 */
void Menu::copyGraph(Graph<string> *base, Graph<string> *g) {
    for (auto vertex: base->getVertexSet())      // 1º Copy all vertexes
        g->addVertex(vertex->getInfo());

    for (auto vertex: base->getVertexSet())
        for (auto edge: vertex->getAdj())       // 2º Copy outgoing edges
            g->addEdge(edge->getOrig()->getInfo(), edge->getDest()->getInfo(), edge->getWeight());
}

/**
 * @brief Removes a reservoir or a station.
 * This function marks a reservoir or station vertex in the graph as removed by
 * setting the removed flag of that vertex to true.
 * @param code The code of the reservoir or station to be removed.
 * @return none
 */
void Menu::removeReservoirOrStation(string code) {
    graph.findVertex(code)->setRemoved(true);
}


/**
 * @brief Adds a reservoir or a station.
 * This function marks a reservoir or station vertex in the graph as not removed by
 * setting the removed flag of that vertex to true.
 * @param code The code of the reservoir or station to be added.
 * @return none
 */
void Menu::addReservoirOrStation(string code) {
    graph.findVertex(code)->setRemoved(false);
}

/**
 * @brief Removes a pipeline.
 * This function removes the pipeline between the source ('codeSour') and destination ('codeDest') vertices.
 * @param codeSour A string with the code of the source vertex of the pipeline to be removed.
 * @param codeDest A string with the code of the destination vertex of the pipeline to be removed.
 * @return none
 */
void Menu::removePipeline(string codeSour, string codeDest) {
    graph.removeEdge(codeSour, codeDest);
}

/**
 * @brief Adds a pipeline.
 * This function adds the pipeline between the source ('codeSour') and destination ('codeDest') vertices.
 * @param codeSour A string with the code of the source vertex of the pipeline to be added.
 * @param codeDest A string with the code of the destination vertex of the pipeline to be added.
 * @return none
 */
void Menu::addPipeline(string codeSour, string codeDest) {
    Vertex<string>* v = baseGraph.findVertex(codeSour);
    for (auto e: v->getAdj())
        if (e->getDest()->getInfo() == codeDest)
            graph.addEdge(codeSour, codeDest, e->getWeight());
}

/**
 * @brief Restores elements that were previously removed from the graph.
 * This function receives a vector of the codes of the reservoirs, stations or pipelines
 * removed and adds them back to the graph.
 * @param v A vector containing codes of elements that were eliminated.
 * @return none
 * @details Complexity O(E), E: number of edges.
 */
void Menu::restore(vector<string> v) {
    for (string code: v) {
        if (code.size() <= 5)
            addReservoirOrStation(code);
        else {
            size_t pos = code.find("->");
            addPipeline(code.substr(0, pos), code.substr(pos + 2));
        }
    }
}

/**
 * @brief Saves the new flow results after the changes.
 * This function saves the previous flow results, recalculates the maximum flow in
 * the modified graph and updates the flow results.
 * @return A vector with the new flow results for each city.
 * @details Complexity O(V * E^2), V: number of vertices, E: number of vertices.
 */
vector<int> Menu::saveNewResults() {
    vector<int> new_res;
    for (int i = 0; i < cities.size()+1; i++) new_res.push_back(results[i].first);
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

/**
 * @brief Computes the differences in flow capacities for each city.
 * This function compares the flow stored in the results vector with the provided vector
 * with new flow capacities and stores the cities where the flow capacities have changed.
 * @param vect A vector containing the new flow capacities for each city.
 * @return A vector of pairs with the id of the affected cities and their new flow capacities.
 * @details Complexity O(C), C: number of cities.
 */
vector<pair<int, int>> Menu::diffCities(vector<int> vect) {
    vector<pair<int, int>> affected;
    for (int i = 1; i < cities.size()+1; i++)
        if (results[i].first != vect[i])
            affected.push_back(make_pair(i,vect[i]));

    return affected;
}

/**
 * @brief Computes the differences in the flow after removing pumping stations.
 * This function loops over all pumping stations, removes them from the graph temporarily,
 * computes the new flow capacities and identifies the affected cities. It also prints the
 * changes in the flow for each affected city.
 * @return none
 */
void Menu::diffRmStation() {
    cout << "Remove pumping station -----------" << endl;
    cout << "City: before -> after || demand" << endl << endl;

    for (int ind = 1; ind < stations.size()+1; ind++) {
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

/**
 * @brief Computes the differences in the flow after removing pipes.
 * This function loops over all pipes, removes them from the graph temporarily, computes the new flow capacities and
 * identifies the affected cities. It also prints the changes in the flow for each affected city.
 * @return none.
 * @details Complexity O(E^2*C), E=number of edges, C=number of cities.

 */
void Menu::diffRmPipe() {
    cout << "Remove pipelines --------------------------" << endl;
    cout << "Affected City: pipe source -> pipe target | Water deficit/increase from initial" << endl << endl;

    map<int, vector<pair<string,string>>> mapCities;
    map<int, vector<int>> mapDefic;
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
                    mapDefic[p.first].push_back(p.second);
                }
                addPipeline(orig, dest);
            }
        }
    }

    for (int i = 1; i < cities.size()+1; i++) {
        cout << "C_" << i << ": " << endl;
        int ind = 0;
        for (pair<string,string> p: mapCities[i]) {
            int def = results[i].first - mapDefic[i][ind];
            if (def > 0)
                cout << p.first << " -> " << p.second << " || Deficit: -" << def << endl;
            else if (def < 0)
                cout << p.first << " -> " << p.second << " || Increase: +" << -def << endl;
            ind++;
        }
        cout << endl << endl;
    }
}

/**
 * @brief Computes the average of differences between capacity and flow for each pipe.
 * Also computes the max difference value passed by argument.
 * @param maxDiff Int to put the value of the max difference.
 * @return The value of the average.
 * @details Complexity O(E), E: number of edges.
 */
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

/**
 * @brief Computes the variance of differences between capacity and flow for each pipe.
 * @return The value of the variance.
 * @details Complexity O(E), E: number of edges.
 */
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

    return total/(c-1);
}

/**
 * @brief Calculates and shows the water deficit for each city if it is positive.
 * This function initializes an unordered map to store the delivered water amounts for each city. It
 * iterates through the results vector and calculates the deficit for each city by subtracting the flow
 * from the weight. If the deficit is positive it shows a message indicating the deficit for that city.
 * @return None
 * @details Complexity O(C), C: number of cities.
 */
void Menu::waterDeficit() {
    unordered_map<string, double> delivered;
    for(const auto &city: cities) {
        delivered[city.first]=0.0;
    }
    int i=1;
    cout << "City: Water deficit -> flow || demand" << endl;
    while (i < results.size()) {
        double deficit = results[i].second - results[i].first;
        if (deficit > 0) {
            cout << "(C_" << i << ") "<< cities.find("C_"+ to_string(i))->second.getName()<< ": " << deficit << " m3/sec -> " << results[i].first << " || " << results[i].second << endl;
        }
        i++;
    }
}

/**
 * @brief Finds if there is a cycle between two vertex.
 * Checks if the target is in the path of the source.
 * @param s Source vertex.
 * @param t Target vertex.
 * @return True if there is a cycle, False otherwise.
 * @details Complexity O(E), E: number of edges.
 */
template <class T>
bool isCycle(Vertex<T> *s, Vertex<T> *t){
    if (s == t) return true;
    while (s->getPath() != nullptr && s->getInfo()[0] != 'R'){
        if (s->getPath()->getOrig() == t) return true;
        s = s->getPath()->getOrig();
    }
    return false;
}
/**
 * @brief Finds the longest paths with capacity to hold a flow from a given source.
 * @param s Source vertex.
 * @param flow Int flow of the new path.
 * @return void.
 * @details Complexity O(V + E^2), E: number of edges, V: number of vertices.
 */
void Menu::reweightEdge(Vertex<string> *s, int flow){
    for (auto v : graph.getVertexSet()){
        v->setVisited(false);
        v->setPath(nullptr);
    }
    s->setVisited(true);
    std::queue<Vertex<string> *> q;
    q.push(s);
    while(!q.empty()) {
        auto v = q.front();
        q.pop();
        for(auto e: v->getAdj()) {
            auto d = e->getDest();
            int residual = e->getWeight() - e->getFlow();
            if (residual < flow || isCycle(v,d) || d->getInfo()[0] == 'C') continue;
            d->setPath(e);
            q.push(d);
        }
    }
}
/**
 * @brief Balance algorithm to minimize the differences between capacity and flow for each pipe.
 * This function redirects the flow of an edge if there is a longer path.
 * Half the incoming flow goes to the new path and the original edge get his flow cut in half.
 * @return void.
 * @details Complexity O(K*E*(V + E^2)), k: number of balances while the graph is improving,
 * E: number of edges, V: number of vertices.
 */
void Menu::balance(){
    bool change = true;
    while (change){
        change = false;
        for (auto v : graph.getVertexSet()){
            if (v->getInfo() == "source" || v->getInfo() == "target" || v->getInfo()[0] == 'C') continue;
            for (auto e : v->getAdj()){
                if (e->getFlow() == 0) continue;
                reweightEdge(v, e->getFlow());
                if (e->getDest()->getPath() != nullptr && e->getDest()->getPath() != e){
                    augmentFlowAlongPath(v,e->getDest(),e->getFlow()/2);
                    e->setFlow(e->getFlow()/2);
                    change = true;
                }
            }
        }
    }
}



