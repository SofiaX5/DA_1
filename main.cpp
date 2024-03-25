#include <iostream>
#include "DisplayMenu.h"
#include <sstream>

int main() {
    Menu menu = Menu();
    menu.loadInfos();
    menu.copyBaseGraph(&menu.auxGraph);


    int total = 0;
    for (Vertex<string> *v : menu.graph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            double f = menu.edmondsKarp(&menu.graph,v->getInfo());
            cout <<v->getInfo()<<" : "<<f<< endl;
            total += f;
        }
    }


    //menu.removeReservoirOrStation("R_21");

    for (Vertex<string> *v : menu.auxGraph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            cout <<v->getInfo()<<" : "<<menu.edmondsKarp(&menu.auxGraph,v->getInfo())<< endl;
        }
    }

    
    /*
    for (string s: menu.graph.bfs("R_5"))
        cout << s << " - ";
    */

    //int maxDiff = 0;
    //cout << total << "," << menu.avgDiffereceFlowCapacity(maxDiff) << "," << maxDiff;
    return 0;
}
