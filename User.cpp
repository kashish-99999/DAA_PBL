#include "User.h"
#include <iostream>
#include <fstream>
#include <vector>
#include "Utilities.h"

extern vector<User> users;

bool signup(string uname, string role) {
    string pass;
    while(true){
        cout<<"Enter Password: "; cin>>pass;
        if(isStrongPassword(pass)) break;
        else cout<<"Weak password! Must be 8+ chars with upper, lower, digit, special.\n";
    }
    for(auto &u:users) if(u.username==uname) {
        cout<<"Username already exists!\n"; return false;
    }
    users.push_back({uname,pass,role});
    cout<<"Signup successful!\n";
    saveUsers(role+".txt",role);
    return true;
}
