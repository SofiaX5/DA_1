//
// Created by Alexandre on 06/03/2024.
//

#ifndef PROJETO1_CITY_H
#define PROJETO1_CITY_H
#include <string>
using namespace std;

class City {
private:
    string city;
    int id;
    string code;
    int demand;
    int population;
public:
    City(string city_, int id_, string code_, int demand_, int population_);
    string getName();

    double getDemand() const;
};


#endif //PROJETODA1_CITY_H
