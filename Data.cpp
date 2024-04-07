
#include "Data.h"

/**
 * @brief Loading reservoir data from a CSV file.
 * This function reads data from the CSV file that contains reservoir information
 * ignoring the first line (headers), creates Reservoir objects, adds vertices with
 * the code of the reservoir to the graph, sets its dist to the value of max delivery
 * and inserts the Reservoir objects mapped to their code into the reservoirs unordered map.
 *
 * @param graph Pointer to the graph.
 * @param reservoirs Pointer to the unordered map containing Reservoir objects and its code.
 * @complexity O(n*m) where n is the number of lines in the CSV file and m is the number
 * words in that line.
 */
void Data::loadReservoirs(Graph<string> *graph, unordered_map<string, Reservoir> *reservoirs){
    ifstream in("Reservoir.csv");
    vector<string> temp;
    string line;
    getline(in, line);  //ignorar a primeira linha

    while (getline(in, line)) {
        istringstream iss(line);
        string eachWord;

        while (getline(iss, eachWord, ',')) temp.push_back(eachWord);
        Reservoir reservoir = Reservoir(temp[0],temp[1],stoi(temp[2]),temp[3],stoi(temp[4]));
        graph->addVertex(temp[3]);
        auto v = graph->findVertex(temp[3]);
        v->setDist(stoi(temp[4]));
        reservoirs->insert({ temp[3], reservoir});
        temp.clear();
    }
}

/**
 * @brief Loading station data from a CSV file.
 * This function reads data from the CSV file that contains station information
 * ignoring the first line (headers), creates Station objects, adds vertices with
 * the code of the station to the graph and inserts the Station objects mapped to
 * their code into the stations unordered map.
 *
 * @param graph Pointer to the graph.
 * @param stations Pointer to the unordered map containing Station objects and its code.
 * @complexity O(n*m) where n is the number of lines in the CSV file and m is the number
 * words in that line.
 */
void Data::loadStations(Graph<string> *graph, unordered_map<string, Station> *stations){
    ifstream in("Stations.csv");
    vector<string> temp;
    string line;
    getline(in, line);  //ignorar a primeira linha

    while (getline(in, line)) {
        istringstream iss(line);
        string eachWord;

        while (getline(iss, eachWord, ',')) temp.push_back(eachWord);
        Station station = Station(stoi(temp[0]),temp[1]);
        graph->addVertex(temp[1]);
        stations->insert({ temp[1], station});
        temp.clear();
    }
}

/**
 * @brief Loading city data from a CSV file.
 * This function reads data from the CSV file that contains cities information
 * ignoring the first line (headers), creates City objects, adds vertices with
 * the code of the city to the graph and inserts the City objects mapped to
 * their code into the cities unordered map.
 *
 * @param graph Pointer to the graph.
 * @param cities Pointer to the unordered map containing City objects and its code.
 * @complexity O(n*m) where n is the number of lines in the CSV file and m is the number
 * words in that line.
 */
void Data::loadCities(Graph<string> *graph, unordered_map<string, City> *cities){
    ifstream in("Cities.csv");
    vector<string> temp;
    string line;
    getline(in, line);  //ignorar a primeira linha

    while (getline(in, line)) {
        istringstream iss(line);
        string eachWord;

        while (getline(iss, eachWord, ',')) temp.push_back(eachWord);
        City city = City(temp[0],stoi(temp[1]),temp[2],stoi(temp[3]),stoi(temp[4]));
        graph->addVertex(temp[2]);
        cities->insert({ temp[2], city});
        temp.clear();
    }
}

/**
 * @brief Loading pipe data from a CSV file.
 * This function reads data from the CSV file that contains cities information
 * ignoring the first line (headers) and adds an edge to the graph if its direction
 * is unidirectional (1) or adds a bidirectional edge if it is bidirectional (0).
 *
 * @param graph Pointer to the graph.
 * @complexity O(n*m) where n is the number of lines in the CSV file and m is the number
 * words in that line.
 */
void Data::loadPipes(Graph<string> *graph){
    ifstream in("Pipes.csv");
    vector<string> temp;
    string line;
    getline(in, line);  //ignorar a primeira linha

    while (getline(in, line)) {
        istringstream iss(line);
        string eachWord;

        while (getline(iss, eachWord, ',')) temp.push_back(eachWord);
        if (stoi(temp[3]))
            graph->addEdge(temp[0], temp[1], stoi(temp[2]));
        else
            graph->addBidirectionalEdge(temp[0], temp[1], stoi(temp[2]));
        temp.clear();
    }
}

