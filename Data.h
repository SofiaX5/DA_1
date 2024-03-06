//
// Created by Alexandre on 06/03/2024.
//

#ifndef PROJETODA1_DATA_H
#define PROJETODA1_DATA_H
#include "City.h"
#include "Reservoir.h"
#include "Station.h"
#include "/DataStructures/Graph.h"

template<T>
class Data {
private:
    Graph<string> graph;
public:
    loadReservoirs();
    loadStations();
    loadCities();
    loadPipes();
};


#endif //PROJETODA1_DATA_H
