#include "City.h"

/**
 * @brief Constuctor of the City class.
 *
 * Construtor that initializes the atributes of the City class.
 *
 * @param city_ the name of the city.
 * @param id_ The identifier of the city.
 * @param code_ The code of the city.
 * @param demand_ The demand of the city.
 * @param population_ The population of the city.
 */
City::City(string city_, int id_, string code_, int demand_, int population_):
        city(city_), id(id_), code(code_), demand(demand_), population(population_) {}

/**
 * @brief Get of the name of the city.
 *
 * Getter function that returns the name of the city.
 *
 * @return The name of the city.
 */
string City::getName(){
    return city;
}

/**
 * @brief Get the demand of the city.
 *
 * Getter function that returns the demand of the city.
 *
 * @return The demand of the city.
 * @note This function is constant.
 */
double City::getDemand() const {
    return demand;
}
