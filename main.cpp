#include <iostream>
#include "DisplayMenu.h"
#include <sstream>

int main() {
    Menu menu = Menu();
    //menu.loadInfos();
    menu.graph.addVertex("1");
    menu.graph.addVertex("2");
    menu.graph.addVertex("3");
    menu.graph.addVertex("4");
    menu.graph.addVertex("5");
    menu.graph.addVertex("6");
    menu.graph.addVertex("7");
    menu.graph.addVertex("8");
    menu.graph.addVertex("9");
    menu.graph.addEdge("1","2",5);
    menu.graph.addEdge("1","3",5);
    menu.graph.addEdge("1","4",5);
    menu.graph.addEdge("4","5",5);
    menu.graph.addEdge("5","6",5);
    menu.graph.addEdge("6","7",5);
    menu.graph.addEdge("2","7",10);
    menu.graph.addEdge("3","7",5);
    menu.graph.addEdge("7","9",5);
    menu.graph.addEdge("7","8",5);
    menu.graph.addEdge("8","9",5);
    int total = menu.edmondsKarp(&menu.graph,"9");
    cout <<"Total : "<< total << endl;
    for (auto v : menu.graph.getVertexSet()){
        cout << v->getInfo() << "[" << v->getCombin().first << "," << v->getCombin().second << "]" << endl;
    }
    int maxDiff = 0;
    cout << menu.avgDiffereceFlowCapacity(maxDiff)<<","<<maxDiff << endl;
    return 0;
}
