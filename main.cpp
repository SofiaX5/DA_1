#include <iostream>
#include "DisplayMenu.h"
#include <sstream>

int main() {

    Menu menu = Menu();
    menu.loadInfos();
    vector<int> orig;
    vector<int> vect;
    vector<int> vect2;
    string s = "R_19";
    for (int i = 0; i < 23; i++) {
        orig.push_back(0); vect.push_back(0); vect2.push_back(0);
    }

    Graph<string> extGraph;
    menu.copyBaseGraph(&menu.auxGraph);

    vector<string> vec = menu.graph.bfs(s);
    vec.erase(vec.begin());
    menu.copyBaseGraphVec(&extGraph, vec);


    for (Vertex<string> *v : menu.graph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            double f = menu.edmondsKarp(&menu.graph,v->getInfo());
            if (v->getInfo().size() == 3) {
                orig[v->getInfo()[2]-'0'] = f;
                vect[v->getInfo()[2]-'0'] = f;
            }
            else {
                int a = (v->getInfo()[2]-'0')*10 + (v->getInfo()[3]-'0');
                orig[a] = f;
                vect[a] = f;
            }
        }
    }

    for (Vertex<string> *v : extGraph.getVertexSet())
        if (v->getInfo()[0] == 'C') {
            double f = menu.edmondsKarp(&extGraph,v->getInfo());
            if (v->getInfo().size() == 3)
                vect[v->getInfo()[2]-'0'] = f;
            else {
                int a = (v->getInfo()[2]-'0')*10 + (v->getInfo()[3]-'0');
                vect[a] = f;
            }
        }

    cout << endl;

    menu.removeReservoirOrStation(s);
    for (Vertex<string> *v : menu.auxGraph.getVertexSet()) {
        if (v->getInfo()[0] == 'C') {
            double f = menu.edmondsKarp(&menu.auxGraph,v->getInfo());
            if (v->getInfo().size() == 3)
                vect2[v->getInfo()[2]-'0'] = f;
            else {
                int a = (v->getInfo()[2]-'0')*10 + (v->getInfo()[3]-'0');
                vect2[a] = f;
            }
        }
    }

    menu.Diff(orig, vect);
    cout << "-------------------------------------------------" << endl;
    menu.Diff(orig, vect2);

    return 0;

    /* Testes Sofia ---------------------
    Menu menu = Menu();
    menu.loadInfos();
    Graph<string> extGraph;
    menu.copyBaseGraph(&menu.auxGraph);

    vector<string> vec = menu.graph.bfs("R_1");
    vec.erase(vec.begin());
    menu.copyBaseGraphVec(&extGraph, vec);
    for (Vertex<string> *v : extGraph.getVertexSet())
        if (v->getInfo()[0] == 'C')
            cout <<v->getInfo()<<" : "<<menu.edmondsKarp(&extGraph,v->getInfo())<< endl;

    cout << endl;

    menu.removeReservoirOrStation("R_1");
    for (Vertex<string> *v : menu.auxGraph.getVertexSet()){
        if (v->getInfo()[0] == 'C'){
            cout <<v->getInfo()<<" : "<<menu.edmondsKarp(&menu.auxGraph,v->getInfo())<< endl;
        }
    }
     */
}
