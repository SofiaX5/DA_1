//
// Created by Alexandre on 06/03/2024.
//

#include "City.h"

City::City(string city_, int id_, string code_, int demand_, int population_):
        city(city_), id(id_), code(code_), demand(demand_), population(population_) {}
string City::getName(){
    return city;
}

double City::getDemand() const {
    return demand;
}
