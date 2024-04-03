//
// Created by Alexandre on 06/03/2024.
//

#include "Data.h"
void Data::loadReservoirs(Graph<string> *graph, unordered_map<string, Reservoir> *reservoirs){
    ifstream in("Reservoirs_Madeira.csv");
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

void Data::loadStations(Graph<string> *graph, unordered_map<string, Station> *stations){
    ifstream in("Stations_Madeira.csv");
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

void Data::loadCities(Graph<string> *graph, unordered_map<string, City> *cities){
    ifstream in("Cities_Madeira.csv");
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

void Data::loadPipes(Graph<string> *graph){
    ifstream in("Pipes_Madeira.csv");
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

