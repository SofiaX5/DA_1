
#include "DisplayMenu.h"

/**
 * @brief Opens the main menu and does some necessary operations.
 * This function loads information about reservoirs, stations, cities and pipes,
 * adds super vertices to the graph, copies the base graph to another graph, saves
 * the results of of the maximum flow algorithm and displays the base menu.
 * @return None
 */
void DisplayMenu::OpenMenu() {
    menu.loadInfos();
    menu.addSuper(menu.getGraph());
    menu.copyGraph(menu.getGraph(), menu.getBaseGraph());
    menu.saveResults();
    Base();
}

/**
 * @brief Closes the menu.
 * This function closes the menu and returns 0.
 * @return 0
 */
int DisplayMenu::CloseMenu(){
    return 0;
}

/**
 * @brief Displays the base menu and lets user choose what he wants to display.
 * This function displays the base menu options and executes the corresponding
 * function based on the user's choice.
 * @return None
 */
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

/**
 * @brief Displays options for computing maximum amount of water.
 * This function lets the user to choose between calculating the maximum flow for a single city
 * or for all cities. Then, it executes the corresponding function based on the user's choice.
 * It also has an option for closing the menu.
 * @return None
 */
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

/**
 * @brief Displays the maximum amount of water for a specific city.
 * This function lets the user to enter the city's code or name. After receiving input,
 * it displays the flow and demand for that city if the city exists. Otherwise, it asks
 * the user to enter the city again.
 * @return None
 */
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

/**
 * @brief Displays the maximum amount of water for all cities.
 * This function iterates through the results and prints the flow and demand for each city.
 * Then, it displays the maximum flow computed for all cities.
 * @return None
 */
void DisplayMenu::MaxFlowAll() {
    cout << "------------| Maximum amount of water for all cities |------------" << endl;
    cout << "City -> flow || demand" << endl;
    for (int i = 1; i < menu.getResults().size(); i++) {
        pair<int,int> p = menu.getResults()[i];
        cout << "(C_" << i << ") "<< menu.getCities().find("C_"+ to_string(i))->second.getName() <<" -> " << p.first << " || " << p.second << endl;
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

/**
 * @brief Displays cities that cannot be supplied by the desired water rate.
 * This function calls the waterDeficit function from the Menu.cpp to compute and display
 * the water deficit for each city. Then, it makes the user return to the base menu.
 * @return None
 */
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

/**
 * @brief Displays balanced distribution of water to each city.
 * This function calculates the average difference in flow capacity and variance before
 * and after balancing. Then, it displays the changes in average and variance and also
 * in the maximum difference. Finally, it makes the user return to the base menu.
 * @return None
 */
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
    cout << "The average has gone from " << iAvg << " to " << fAvg << " - a " << iAvg - fAvg << " improvement" << endl;
    cout << "The varience has gone from " << iVarience << " to " << fVarience << " - a " << iVarience - fVarience << " improvement" << endl;
    cout << "The max pipe difference has gone from " << iMaxDiff << " to " << fMaxDiff << " - a " << iMaxDiff - fMaxDiff << " improvement" << endl;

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

/**
 * @brief Displays the list of affected cities.
 * This function shows the affected cities for pumping stations or pipelines based on
 * the user's choice. Then, it makes the user return to the base menu.
 * @return None
 */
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
            menu.diffRmPipe();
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

/**
 * @brief Change network options.
 * This function gives options for changing the network configuration and lets
 * the user remove reservoirs, pumping stations or pipelines. Then, it calls the
 * corresponding function to do the removal.
 * @return None
 */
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
        newNetwork = false;
        removedCodes.clear();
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

/**
 * @brief Remove Reservoir.
 * This function lets the user enter the name or code of the reservoir to be removed and, if it is valid,
 * removes the chosen reservoir from the network, adds its code to the list of removed codes and lets
 * the user know that the removal was done. Then, it displays the askContinue menu. If the user writes
 * '0' it goes back to the base menu.
 * @return None
 */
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

    if (k == "0") Changes();
    else {
        menu.removeReservoirOrStation(r);
        removedCodes.push_back(r);
        cout << endl;
        cout << "The reservoir " << r << " was removed!" << endl << endl;
        askContinue();
    }
}

/**
 * @brief Remove Station.
 * This function lets the user enter the code of the station to be removed and, if it is valid, removes
 * the chosen station from the network, adds its code to the list of removed codes and lets the user
 * know that the removal was done. Then, it displays the askContinue menu. If the user writes '0' it
 * goes back to the base menu.
 * @return None
 */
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

    if (k == "0") Changes();
    else {
        menu.removeReservoirOrStation(s);
        removedCodes.push_back(s);
        cout << endl;
        cout << "The station " << s << " was removed!" << endl << endl;
        askContinue();
    }
}

/**
 * @brief Remove Pipe.
 * This function lets the user enter the source and target vertices (codes or names) of the pipe to be removed
 * and, if it is valid, removes the chosen pipe from the network, adds its its source and target to the list of
 * removed codes and lets the user know that the removal was done. Then, it displays the askContinue menu. If
 * the user writes '0' it goes back to the base menu.
 * @return None
 */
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

    if (a == "0" || b == "0") Changes();
    else {
        string sour = menu.checkVertex(a), dest= menu.checkVertex(b);
        menu.removePipeline(sour, dest);
        removedCodes.push_back(sour+"->"+dest);
        cout << endl;
        cout << "The pipeline from " << sour << " to " << dest << " was removed!" << endl << endl;
        askContinue();
    }
}

/**
 * @brief Continuation menu of the change reservoir, station and pipe functions.
 * This function lets the user choose if he wants to remove more components, check the
 * differences or go back to the base menu.
 * @return None
 */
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

/**
 * @brief Display the affected cities.
 * This function lists the removed reservoirs, stations or pipes and then shows the changes in flow
 * capacity for each city before and after the removal. If no city is affected, it displays that no
 * city was affected. In the end, it goes to the base menu.
 * @return None
 */
void DisplayMenu::displayAffected() {
    cout << "-------------------------| Cities affected |------------------------" << endl;
    cout << "Removed:";

    bool first = true;
    for (string code: removedCodes) {
        if (!first) cout << ",";
        else first = false;

        if (code.size() <= 5 && code[0] == 'R') cout << " reservoir ";
        else if (code.size() <= 5 && code[0] == 'P') cout << " station ";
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

    menu.restore(removedCodes);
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
