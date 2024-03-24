//
// Created by Alexandre on 06/03/2024.
//

#include "Reservoir.h"

Reservoir::Reservoir(string name_, string municipality_, int id_, string code_, int maxDelivery_):
name(name_),municipality(municipality_),id(id_),code(code_),maxDelivery(maxDelivery_){}
string Reservoir::getName(){
    return name;
}
int Reservoir::getMaxDelivery() {
    return maxDelivery;
}