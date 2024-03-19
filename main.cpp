#include <iostream>
#include "DisplayMenu.h"
#include <sstream>

int main() {
    /*
    menu.copyBaseGraph(&menu.auxGraph);

    menu.removePipeline("R_22", "R_20");
    for (Vertex<string> *v : menu.graph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            cout <<v->getInfo()<<" : "<<menu.edmondsKarp(&menu.graph,v->getInfo())<< endl;
        }
    }

    for (Vertex<string> *v : menu.auxGraph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            cout <<v->getInfo()<<" : "<<menu.edmondsKarp(&menu.auxGraph,v->getInfo())<< endl;
        }
    }
    */
    Menu menu = Menu();
    menu.loadInfos();

    DisplayMenu displayMenu = DisplayMenu();
    displayMenu.menu = Menu();
    displayMenu.menu.loadInfos();
    displayMenu.Base();
    return 0;
}
