//
// Created by Alexandre on 19/03/2024.
//

#include "DisplayMenu.h"

int DisplayMenu::CloseMenu() {
    return 0;
}

void DisplayMenu::Base(){
    cout << "----------------------------| Menu |----------------------------" << endl;
    cout << " 1-> Maximum amount of water for a a city" << endl; // 2.1
    cout << " 2-> Cities that cannot be supplied by the desired water rate" << endl; // 2.2
    cout << " 3-> Balanced distribution of water to each city" << endl; // 2.3
    cout << " 4-> Change network" << endl;
    cout << " 0-> Close menu" << endl;
    cout << "----------------------------------------------------------------" << endl;

    std::cout << " Option: ";
    string k; cin >> k;
    while (!(k == "1" || k == "2" || k == "3" || k == "4" || k == "0")) {
        cout << "Invalid input. Option: ";
        cin >> k;
    }
    int option = stoi(k);

    switch (option){
        case 1:
            MaxFlow();
            break;
        case 2:
            //
        case 3:
            //
        case 4:
            Changes();
            break;
        case 0:
            CloseMenu();
        default:
            break;
    }
    cout << endl;
    //Base(); // depois retirar
}

void DisplayMenu::MaxFlow(){
    cout << "----------------------------------------------" << endl;
    cout << " Print the city:  " << endl;
    cout << " 0-> Back" << endl;
    cout << "----------------------------------------------" << endl << endl;

    string k;
    std::cout<<" City: ";
    std::cin>>k;
    if (k == "0") Base();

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
    std::cout<<" Opcao: ";
    std::cin>>k;

    switch (k){
        case 1:
            changeReservoir();
        case 2:
            changeStation();
        case 3:
            changePipe();
        case 0:
            Base();
        default:
            break;
    }
    Changes();
}

void DisplayMenu::changeReservoir(){
    cout << "####################################" << endl;
    cout << " Print the Reservoir:  " << endl;
    cout << " 0-> Back" << endl;
    cout << "####################################" << endl << endl;

    string k;
    std::cout<<" Reservoir: ";
    std::cin>>k;
    if (k == "0") Changes();

    string c = menu.checkReservoir(k);

    if (!c.empty()) Changes(); // Put here the function, Changes is just temporary
    else cout << " Print valid code/name of the Reservoir" << endl;
    changeReservoir();
}

void DisplayMenu::changeStation(){
    cout << "####################################" << endl;
    cout << " Print the Station:  " << endl;
    cout << " 0-> Back" << endl;
    cout << "####################################" << endl << endl;

    string k;
    std::cout<<" Station: ";
    std::cin>>k;
    if (k == "0") Changes();

    string c = menu.checkStation(k);

    if (!c.empty()) Changes(); // Put here the function, Changes is just temporary
    else cout << " Print valid code/name of the Station" << endl;
    changeReservoir();
}

void DisplayMenu::changePipe(){
    cout << "####################################" << endl;
    cout << " Print the Pipe:  " << endl;
    cout << " 0-> Back" << endl;
    cout << "####################################" << endl << endl;

    string k;
    std::cout<<" Pipe: ";
    std::cin>>k;
    if (k == "0") Changes();

    string c; // Need to confirm that the pipe / edge exists in the graph

    if (!c.empty()) Changes(); // Put here the function, Changes is just temporary
    else cout << " Print valid code/name of the Pipe" << endl;
    changeReservoir();
}
