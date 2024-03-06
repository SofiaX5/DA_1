//
// Created by Alexandre on 06/03/2024.
//

#include "Data.h"
Data::loadReservoirs(){
    ifstream in("Project1DataSetSmall/Reservoirs_Madeira.csv");
    vector<string> temp;
    string line;
    getline(in, line);  //ignorar a primeira linha

    while (getline(in, line)) {
        istringstream iss(line);
        string eachWord;

        while (getline(iss, eachWord, ',')) temp.push_back(eachWord);
        Reservoir reservoir = Reservoir(temp[0],temp[1],stoi(temp[2]),temp[3],stoi(temp[4]));
        
        temp.clear();
    }
}
Data::loadStations(){
    ifstream in("Project1DataSetSmall/Stations_Madeira.csv");
    vector<string> temp;
    string line;
    getline(in, line);  //ignorar a primeira linha

    while (getline(in, line)) {
        istringstream iss(line);
        string eachWord;

        while (getline(iss, eachWord, ',')) temp.push_back(eachWord);
        Station station = Station(stoi(temp[0]),temp[1]);

        temp.clear();
    }
}
Data::loadCities(){
    ifstream in("Project1DataSetSmall/Cities_Madeira.csv");
    vector<string> temp;
    string line;
    getline(in, line);  //ignorar a primeira linha

    while (getline(in, line)) {
        istringstream iss(line);
        string eachWord;

        while (getline(iss, eachWord, ',')) temp.push_back(eachWord);
        City city = City(temp[0],stoi(temp[1]),temp[2],stoi(temp[3]),stoi(temp[4]));

        temp.clear();
    }
}
Data::loadPipes(){
    ifstream in("Project1DataSetSmall/Pipes_Madeira.csv");
    vector<string> temp;
    string line;
    getline(in, line);  //ignorar a primeira linha

    while (getline(in, line)) {
        istringstream iss(line);
        string eachWord;

        while (getline(iss, eachWord, ',')) temp.push_back(eachWord);


        temp.clear();
    }
}

