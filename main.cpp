#include <iostream>
#include "DisplayMenu.h"
#include <sstream>

int main() {

    Menu menu = Menu();
    menu.loadInfos();
    Graph<string> extGraph;
    menu.copyBaseGraph(&menu.auxGraph);
    /*
    vector<string> vec = menu.graph.bfs("PS_1");
    vec.erase(vec.begin());
    menu.copyBaseGraphVec(&extGraph, vec);
    for (Vertex<string> *v : extGraph.getVertexSet())
        if (v->getInfo()[0] == 'C')
            cout <<v->getInfo()<<" : "<<menu.edmondsKarp(&extGraph,v->getInfo())<< endl;

    cout << endl;*/

    menu.removePipeline("PS_9", "PS_10");
    menu.removePipeline("PS_4", "PS_5");
    for (Vertex<string> *v : menu.auxGraph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            cout <<v->getInfo()<<" : "<<menu.edmondsKarp(&menu.auxGraph,v->getInfo())<< endl;
        }
    }

    /*
    Menu menu = Menu();
    menu.loadInfos();
    int total = 0;
    for (Vertex<string> *v : menu.graph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            double f = menu.edmondsKarp(&menu.graph,v->getInfo());
            cout <<v->getInfo()<<" : "<<f << ", maxDemand : " << menu.cities.find(v->getInfo())->second.getDemand()<< endl;
            total += f;
        }
    }
    int maxDiff = 0;
    cout << "MaxFlow: " << total << endl;
    cout << "AVG Diff: "<< menu.avgDiffereceFlowCapacity(maxDiff) << " and MaxDiff: " << maxDiff << endl;
    cout << "Varience: " << menu.varianceOfDifferences() << endl;
    for (Vertex<string> *v : menu.graph.getVertexSet()){
        if (v->getInfo()[0] == 'R'){
            cout << v->getInfo() << "," << v->getDist() << endl;
        }
    }*/
    return 0;

    /* Testes Sofia ---------------------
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
     */
}
