#include <iostream>
#include "DisplayMenu.h"
#include <sstream>

int main() {
    Menu menu = Menu();
    menu.loadInfos();
    int total{};
    for (Vertex<string> *s : menu.graph.getVertexSet())
        if (s->getInfo()[0] == 'C')
            total += menu.edmondsKarp(&menu.graph,s->getInfo());
    int maxDiff = 0;
    cout << "Total flow :" << total << endl;
    cout << menu.avgDiffereceFlowCapacity(maxDiff)<<","<<maxDiff << endl;
    return 0;
}
