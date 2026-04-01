#include "Train.h"
#include <iostream>
#include <vector>
using namespace std;

extern vector<Train> trains;

void addTrain(string id, string name, int seats) {
    trains.push_back({id,name,seats});
    cout<<"Train added: "<<name<<" with ID "<<id<<" and "<<seats<<" seats.\n";
}

void viewTrains() {
    if(trains.empty()) {
        cout<<"No trains available!\n";
        return;
    }
    cout<<"\nAvailable Trains:\n";
    for(auto &t:trains) {
        cout<<"ID:"<<t.id<<" Name:"<<t.name<<" Seats:"<<t.seats<<"\n";
    }
}
