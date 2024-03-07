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
private:
    Graph<string> graph;
    unordered_map<string, Reservoir> reservoirs;
    unordered_map<string, Station> stations;
    unordered_map<string, City> cities;

public:
    static void loadReservoirs();
    void loadStations();
    void loadCities();
    void loadPipes();
};


#endif //PROJETODA1_DATA_H
