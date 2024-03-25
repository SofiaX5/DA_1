//
// Created by Alexandre on 06/03/2024.
//

#ifndef PROJETODA1_RESERVOIR_H
#define PROJETODA1_RESERVOIR_H

#include <string>
#include <iostream>
using namespace std;


class Reservoir {
private:
    string name;
    string municipality;
    int id;
    string code;
    int maxDelivery;
public:
    Reservoir(string name_, string municipality_, int id_, string code_, int maxDelivery_);
    string getName();
    int getMaxDelivery();
};


#endif //PROJETODA1_RESERVOIR_H
