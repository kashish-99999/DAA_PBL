#ifndef TRAIN_H
#define TRAIN_H
#include <string>
using namespace std;

struct Train {
    string id;
    string name;
    int seats;
};

void addTrain(string id, string name, int seats);
void viewTrains();

#endif
