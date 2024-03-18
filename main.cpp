#include <iostream>
#include "Menu.h"

int main() {
    Menu menu = Menu();
    menu.loadInfos();
    for (Vertex<string> *v : menu.graph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            cout <<v->getInfo()<<" : "<<menu.edmondsKarp(&menu.graph,v->getInfo())<< endl;
        }
    }
    return 0;
}
