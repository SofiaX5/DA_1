#include <iostream>
#include "DisplayMenu.h"
#include <sstream>

int main() {
    Menu menu = Menu();
    //menu.copyBaseGraph(&menu.auxGraph);

    //menu.removePipeline("R_22", "R_20");
    int total = 0;
    menu.loadInfos();
    menu.graph.addVertex("source");
    menu.graph.addVertex("target");
    for (Vertex<string> *v : menu.graph.getVertexSet()){
        if (v->getInfo()[0] == 'R'){
            menu.graph.addEdge("source",v->getInfo(),menu.reservoirs.find(v->getInfo())->second.getMaxDelivery());
        }
        else if (v->getInfo()[0] == 'C'){
            menu.graph.addEdge(v->getInfo(),"target",menu.cities.find(v->getInfo())->second.getDemand());
        }
    }
    cout << menu.graph.findVertex("source")->getAdj().size() << endl;
    cout << menu.graph.findVertex("target")->getIncoming().size() << endl;
    total = menu.edmondsKarp(&menu.graph,"source","target");
    for (auto v : menu.graph.findVertex("source")->getAdj()){
        menu.graph.removeEdge("source",v->getDest()->getInfo());
    }
    for (auto v : menu.graph.findVertex("target")->getIncoming()){
        menu.graph.removeEdge(v->getOrig()->getInfo(),"target");
    }
    /*
    for (Vertex<string> *v : menu.graph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            total += menu.edmondsKarp(&menu.graph,v->getInfo(),menu.cities.find(v->getInfo())->second.getDemand());
        }
    }*/
    cout << total << endl;
    int maxDiff = 0;
    cout << menu.avgDiffereceFlowCapacity(maxDiff)<<","<<maxDiff << endl;

    /*Menu menu = Menu();
    menu.loadInfos();

    DisplayMenu displayMenu = DisplayMenu();
    displayMenu.menu = Menu();
    displayMenu.menu.loadInfos();
    displayMenu.Base();*/
    return 0;
}