//
// Created by Alexandre on 19/03/2024.
//
//cout << "-----------------------------------------------------------------" << endl;

#include "DisplayMenu.h"

void DisplayMenu::OpenMenu() {
    menu.loadInfos();
    menu.addSuper(menu.getGraph());
    menu.copyBaseGraph(menu.getGraph(), menu.getBaseGraph());
    menu.saveResults();
    Base();
}

int DisplayMenu::CloseMenu(){
    return 0;
}

void DisplayMenu::Base(){
    cout << "-----------------------------| Menu |-----------------------------" << endl;
    cout << " 1-> Maximum amount of water for a city or all cities" << endl; // 2.1
    cout << " 2-> Cities that cannot be supplied by the desired water rate" << endl; // 2.2
    cout << " 3-> Balanced distribution of water to each city" << endl; // 2.3
    cout << " 4-> List of affected cities" << endl;
    cout << " 5-> Change network" << endl;
    cout << " 0-> Close menu" << endl;

    cout << endl;
    std::cout << " Option: ";
    string k; cin >> k;
    while (!(k == "1" || k == "2" || k == "3" || k == "4" || k == "5" || k == "0")) {
        cout << "Invalid input. Option: ";
        cin >> k;
    }
    cout << endl << endl;

    int option = stoi(k);
    switch (option){
        case 1:
            MaxFlow();
            break;
        case 2:
            CitiesLack();
            break;
        case 3:
            Balance();
            break;
        case 4:
            ListAffected();
            break;
        case 5:
            newNetwork = true;
            Changes();
            break;
        case 0:
            CloseMenu();
        default:
            break;
    }
}

void DisplayMenu::MaxFlow(){
    cout << "--------------------| Maximum amount of water |-------------------" << endl;
    cout << " 1-> Maximum amount of water for a city" << endl;
    cout << " 2-> Maximum amount of water for all cities" << endl;
    cout << " 0-> Back" << endl << endl;

    std::cout << " Option: ";
    string k; cin >> k;
    while (!(k == "1" || k == "2" || k == "0")) {
        cout << "Invalid input. Option: ";
        cin >> k;
    }
    cout << endl << endl;
    int option = stoi(k);
    switch (option){
        case 1:
            MaxFlowCity();
            break;
        case 2:
            MaxFlowAll();
            break;
        case 0:
            CloseMenu();
        default:
            break;
    }

}
void DisplayMenu::MaxFlowCity() {
    cout << "--------------| Maximum amount of water for a city |--------------" << endl;
    cout << " 0-> Go back to menu" << endl << endl;

    bool first = true;
    string k; getline(cin, k);
    string c = menu.checkCity(k);

    while (c.empty()) {
        if (k == "0") break;

        if (first) { cout << "City (code or name): "; first = false; }
        else cout << "Invalid, try again. City: ";
        getline(cin, k);
        c = menu.checkCity(k);
    }

    if (!c.empty()) {
        int index = menu.numCity(c);
        pair<int,int> p = menu.getResults()[index];
        cout << c << " -> flow: " << p.first << " || demand: " << p.second << endl;
    }
    cout << endl << endl;
    Base();
}

void DisplayMenu::MaxFlowAll() {
    cout << "------------| Maximum amount of water for all cities |------------" << endl;
    cout << "City -> flow || demand" << endl;
    for (int i = 1; i < 23; i++) {
        pair<int,int> p = menu.getResults()[i];
        cout << "C_" << i << " -> " << p.first << " || " << p.second << endl;
    }
    cout << endl;
    cout << "Maximum flow: " << menu.getMaxFlow() << endl;

    cout << endl;
    cout << " 0-> Go back to menu" << endl;
    std::cout << " Option: ";
    string k; cin >> k;
    while (!(k == "0")) {
        cout << "Invalid input. Option: ";
        cin >> k;
    }
    cout << endl << endl;
    Base();
}

void DisplayMenu::CitiesLack(){
    cout << "---| Cities that cannot be supplied by the desired water rate |---" << endl;
    menu.waterDeficit();
    cout << endl;
    cout << " 0-> Go back to menu" << endl;
    std::cout << " Option: ";
    string k; cin >> k;
    while (!(k == "0")) {
        cout << "Invalid input. Option: ";
        cin >> k;
    }
    cout << endl << endl;
    Base();
}

void DisplayMenu::Balance() {
    cout << "----------| Balanced distribution of water to each city |---------" << endl;
    int iMaxDiff = 0;
    double iAvg, iVarience;
    int fMaxDiff = 0;
    double fAvg, fVarience;
    iAvg = menu.avgDiffereceFlowCapacity(iMaxDiff);
    iVarience = menu.varianceOfDifferences();
    menu.balance();
    fAvg = menu.avgDiffereceFlowCapacity(fMaxDiff);
    fVarience = menu.varianceOfDifferences();

    cout << endl;
    cout << "The average has gone from " << iAvg << " to " << fAvg << " , a " << iAvg - fAvg << " improvement" << endl;
    cout << "The varience has gone from " << iVarience << " to " << fVarience << " , a " << iVarience - fVarience << " improvement" << endl;
    cout << "The maxDifference of a pipe has gone from " << iMaxDiff << " to " << fMaxDiff << " , a " << iMaxDiff - fMaxDiff << " improvement" << endl;
    if (fAvg < iAvg || fVarience < iVarience) Balance();

    cout << endl;
    cout << " 0-> Go back to menu" << endl;
    std::cout << " Option: ";
    string k; cin >> k;
    while (!(k == "0")) {
        cout << "Invalid input. Option: ";
        cin >> k;
    }
    cout << endl << endl;
    Base();
}


void DisplayMenu::ListAffected() {
    cout << "--------------------| List of affected cities |-------------------" << endl;
    cout << " 1-> For pumping stations" << endl;
    cout << " 2-> For pipelines" << endl;
    cout << " 0-> Back" << endl << endl;

    std::cout << " Option: ";
    string k; cin >> k;
    while (!(k == "1" || k == "2" || k == "0")) {
        cout << "Invalid input. Option: ";
        cin >> k;
    }
    cout << endl << endl;

    int option = stoi(k);
    switch (option) {
        case 1:
            menu.diffRmStation();
            break;
        case 2:
            break;
        case 0:
            Base();
            break;
        default:
            break;
    }
    if (option != 0) {
        string k2;
        cout << endl;
        cout << " 0-> Go back to menu" << endl;
        std::cout << " Option: ";
        cin >> k2;
        while (!(k2 == "0")) {
            cout << "Invalid input. Option: ";
            cin >> k2;
        }
        cout << endl << endl;
        Base();
    }
}


void DisplayMenu::Changes(){
    cout << "------------------------| Change network |------------------------" << endl;
    cout << "What do you want to remove?" << endl;
    cout << " 1-> Reservoir" << endl;
    cout << " 2-> Pumping station" << endl;
    cout << " 3-> Pipeline" << endl;
    cout << " 0-> Back" << endl << endl;

    std::cout << " Option: ";
    string k; cin >> k;
    while (!(k == "1" || k == "2" || k == "3" || k == "0")) {
        cout << "Invalid input. Option: ";
        cin >> k;
    }
    cout << endl << endl;

    if (newNetwork) {
        menu.clearAuxGraph();
        menu.copyBaseGraph(menu.getBaseGraph(), menu.getAuxGraph());
        newNetwork = false; removedCodes.clear();
    }

    int option = stoi(k);
    switch (option) {
        case 1:
            changeReservoir();
            break;
        case 2:
            changeStation();
            break;
        case 3:
            changePipe();
            break;
        case 0:
            Base();
            break;
        default:
            break;
    }
}

void DisplayMenu::changeReservoir(){
    cout << "-----------------------| Remove Reservoir |-----------------------" << endl;
    cout << " 0-> Back" << endl << endl;

    bool first = true;
    string k; getline(cin, k);
    string r = menu.checkReservoir(k);

    while (r.empty()) {
        if (k == "0") break;

        if (first) { cout << "Reservoir (name or code): "; first = false; }
        else cout << "Invalid, try again. Reservoir: ";
        getline(cin, k);
        r = menu.checkReservoir(k);
    }

    if (k == "0") Base();
    else {
        menu.removeReservoirOrStation(r);
        removedCodes.push_back(r);
        cout << endl;
        cout << "The reservoir " << r << " was removed!" << endl << endl;
        askContinue();
    }
}

void DisplayMenu::changeStation(){
    cout << "------------------------| Remove Station |------------------------" << endl;
    cout << " 0-> Back" << endl << endl;

    bool first = true;
    string k; getline(cin, k);
    string s = menu.checkStation(k);

    while (s.empty()) {
        if (k == "0") break;

        if (first) { cout << "Station (code): "; first = false; }
        else cout << "Invalid, try again. Station: ";
        getline(cin, k);
        s = menu.checkStation(k);
    }

    if (k == "0") Base();
    else {
        menu.removeReservoirOrStation(s);
        removedCodes.push_back(s);
        cout << endl;
        cout << "The station " << s << " was removed!" << endl << endl;
        askContinue();
    }
}

void DisplayMenu::changePipe(){
    cout << "--------------------------| Remove Pipe |-------------------------" << endl;
    cout << " 0-> Back" << endl << endl;


    std::cout << " Pipe source (code or name): ";
    string a; cin >> a;
    std::cout << " Pipe target (code or name): ";
    string b; cin >> b;

    bool c = menu.checkPipeline(a,b);

    while (!c) {
        if (a == "0" || b == "0") break;

        cout << "Invalid input. Pipe source: ";
        cin >> a;
        std::cout << " Pipe target: ";
        cin >> b;
        c = menu.checkPipeline(a,b);
    }

    if (a == "0" || b == "0") Base();
    else {
        string sour = menu.checkVertex(a), dest= menu.checkVertex(b);
        menu.removePipeline(sour, dest);
        removedCodes.push_back(sour+"->"+dest);
        cout << endl;
        cout << "The pipeline from " << sour << " to " << dest << " was removed!" << endl << endl;
        askContinue();
    }
}

void DisplayMenu::askContinue() {
    cout << "------------------------------------------------------------------" << endl;
    cout << "What do you want to do?" << endl;
    cout << " 1-> Remove more" << endl;
    cout << " 2-> Check the differences" << endl;
    cout << " 0-> Go back to menu" << endl << endl;

    std::cout << " Option: ";
    string k; cin >> k;
    while (!(k == "1" || k == "2" || k == "0")) {
        cout << "Invalid input. Option: ";
        cin >> k;
    }
    cout << endl << endl;

    int option = stoi(k);
    switch (option) {
        case 1:
            Changes();
            break;
        case 2:
            displayAffected();
            break;
        case 0:
            Base();
            break;
        default:
            break;
    }
}

void DisplayMenu::displayAffected() {
    cout << "-------------------------| Cities affected |------------------------" << endl;
    cout << "Removed:";

    bool first = true;
    for (string code: removedCodes) {
        if (!first) cout << ",";
        else first = false;

        if (code.size() < 5 && code[0] == 'R') cout << " reservoir ";
        else if (code.size() < 5 && code[0] == 'P') cout << " station ";
        else cout << " pipe ";
        cout << code;
    }
    cout << endl << endl;

    vector<int> new_res = menu.saveNewResults();
    vector<pair<int, int>> diffs = menu.diffCities(new_res);
    bool first2 = true;
    for (pair<int, int> p: diffs) {
        if (first2) {
            first2 = false;
            cout << "City: before -> after || demand" << endl;
        }
        int i = p.first;
        cout <<  "C_" << i << ": " << menu.getResults()[i].first << " -> " << p.second << " || " << menu.getResults()[i].second << endl;
    }
    if (first2)
        cout << "No city is affected!" << endl;


    string k2;
    cout << endl;
    cout << " 0-> Go back to menu" << endl;
    std::cout << " Option: ";
    cin >> k2;
    while (!(k2 == "0")) {
        cout << "Invalid input. Option: ";
        cin >> k2;
    }
    cout << endl << endl;
    Base();
}
