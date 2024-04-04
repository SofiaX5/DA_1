#include "Reservoir.h"

/**
 * @brief Constructor for the Reservoir class.
 *
 * Constructor that initializes the atributes of the Reservoir class.
 *
 * @param name_ The name of the reservoir.
 * @param municipality_ The municipality where the reservoir is located.
 * @param id_ The identifier of the reservoir.
 * @param code_ The code of the reservoir.
 * @param maxDelivery_ The maximum delivery of the reservoir.
 */
Reservoir::Reservoir(string name_, string municipality_, int id_, string code_, int maxDelivery_):
name(name_),municipality(municipality_),id(id_),code(code_),maxDelivery(maxDelivery_){}

/**
 * @brief Get the name of the reservoir.
 *
 * Getter function that returns the name of the reservoir.
 *
 * @return The name of the reservoir.
 */
string Reservoir::getName(){
    return name;
}

/**
 * @brief Get the maximum delivery of the reservoir.
 *
 * Getter function that returns the maximum delivery of the reservoir.
 *
 * @return The maximum delivery of the reservoir.
 */
int Reservoir::getMaxDelivery(){
    return maxDelivery;
}