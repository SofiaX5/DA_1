#include <iostream>
#include "DisplayMenu.h"
#include <sstream>

int main() {
    Menu menu = Menu();
    menu.loadInfos();
    /*
    menu.copyBaseGraph(&menu.auxGraph);

    menu.removePipeline("R_22", "R_20");
    for (Vertex<string> *v : menu.graph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            cout <<v->getInfo()<<" : "<<menu.edmondsKarp(&menu.graph,v->getInfo())<< endl;
        }
    }
    */
    int total = 0;
    for (Vertex<string> *v : menu.graph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            double f = menu.edmondsKarp(&menu.graph,v->getInfo());
            cout <<v->getInfo()<<" : "<<f<< endl;
            total += f;
        }
    }
    int maxDiff = 0;
    cout << "MaxFlow: " << total << endl;
    cout << "AVG Diff: "<< menu.avgDiffereceFlowCapacity(maxDiff) << " and MaxDiff: " << maxDiff << endl;
    cout << "Varience: " << menu.varianceOfDifferences() << endl;
    /*for (Vertex<string> *v : menu.graph.getVertexSet()){
        if (v->getInfo()[0] == 'R'){
            cout << v->getInfo() << "," << v->getDist() << endl;
        }
    }*/
    return 0;
}