#include <iostream>
#include "Data.h"

int main() {
    Data data = Data();
    data.loadReservoirs();
    data.loadStations();
    data.loadCities();
    for (auto v : data.graph.getVertexSet()){
        cout << v->getInfo() << endl;
    }
    return 0;
}
