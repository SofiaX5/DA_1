//
// Created by Alexandre on 06/03/2024.
//

#ifndef PROJETODA1_DATA_H
#define PROJETODA1_DATA_H
#include "City.h"
#include "Reservoir.h"
#include "Station.h"
#include "DataStructures/Graph.h"

#include <fstream>
#include <sstream>
#include <unordered_map>


class Data {
public:
    static void loadReservoirs(Graph<string> *graph, unordered_map<string, Reservoir> *reservoirs);
    static void loadStations(Graph<string> *graph, unordered_map<string, Station> *stations);
    static void loadCities(Graph<string> *graph, unordered_map<string, City> *cities);
    static void loadPipes(Graph<string> *graph);
};


#endif //PROJETODA1_DATA_H
