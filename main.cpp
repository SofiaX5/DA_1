#include <iostream>
#include "DisplayMenu.h"
#include <sstream>

int main() {
    Menu menu = Menu();
    menu.loadInfos();
    Graph<string> extGraph;
    menu.copyBaseGraph(&menu.auxGraph);

    vector<string> vec = menu.graph.bfs("R_7");
    vec.erase(vec.begin());
    menu.copyBaseGraphVec(&extGraph, vec);
    for (Vertex<string> *v : extGraph.getVertexSet())
        if (v->getInfo()[0] == 'C')
            cout <<v->getInfo()<<" : "<<menu.edmondsKarp(&extGraph,v->getInfo())<< endl;

    cout << endl;

    menu.removeReservoirOrStation("R_7");
    for (Vertex<string> *v : menu.auxGraph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            cout <<v->getInfo()<<" : "<<menu.edmondsKarp(&menu.auxGraph,v->getInfo())<< endl;
        }
    }

    return 0;

    /*
    int total = 0;
    for (Vertex<string> *v : menu.graph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            double f = menu.edmondsKarp(&menu.graph,v->getInfo());
            cout <<v->getInfo()<<" : "<<f<< endl;
            total += f;
        }
    }

    menu.removeReservoirOrStation("R_21");
    for (Vertex<string> *v : menu.auxGraph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            cout <<v->getInfo()<<" : "<<menu.edmondsKarp(&menu.auxGraph,v->getInfo())<< endl;
        }
    }


    for (string s: menu.graph.bfs("R_21"))
        cout << s << " - ";


    //int maxDiff = 0;
    //cout << total << "," << menu.avgDiffereceFlowCapacity(maxDiff) << "," << maxDiff;

     */
}
