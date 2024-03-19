//
// Created by Alexandre on 19/03/2024.
//

#include "DisplayMenu.h"



void DisplayMenu::Base(){

    cout << "####################################" << endl;
    cout << " 1-> Maximum amount of water for a a city" << endl; // 2.1
    cout << " 2-> Cities that cannot be supplied by the desired water rate" << endl; // 2.2
    cout << " 3-> Balanced distribution of water to each city" << endl; // 2.3
    cout << " 4-> Change network" << endl;
    cout << " 0-> Close menu" << endl;
    cout << "####################################" << endl << endl;

    int k;
    std::cout<<"Opcao: ";
    std::cin>>k;

    switch (k){
        case 1:
            MaxFlow();
        case 2:
            //
        case 3:
            //
        case 4:
            Changes();
        default:
            break;
    }

    Base();
}
void DisplayMenu::MaxFlow(){
    cout << "####################################" << endl;
    cout << " Print the id of the city:  " << endl; // 2.1
    cout << " 0-> Back" << endl;
    cout << "####################################" << endl << endl;

    string k;
    std::cout<<"City: ";
    std::cin>>k;

    string c = menu.checkCity(k);

    if (!c.empty()) cout << k << " : " << menu.edmondsKarp(menu.getGraph(),c) << endl;
    else cout << " Print valid code/name of the city" << endl;
    MaxFlow();
}
void DisplayMenu::Changes(){
    cout << "####################################" << endl;
    cout << " 1-> Reservoir" << endl;
    cout << " 2-> Pumping station" << endl;
    cout << " 3-> Pipe" << endl;
    cout << " 0-> Back" << endl;
    cout << "####################################" << endl << endl;

    int k;
    std::cout<<"Opcao: ";
    std::cin>>k;

    switch (k){
        case 1:
            MaxFlow();
        case 2:
            //
        case 3:
            //
        case 4:
            Changes();
        case 0:
            Base();
        default:
            break;
    }
    Changes();
}
