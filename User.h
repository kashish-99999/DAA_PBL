#ifndef USER_H
#define USER_H
#include <string>
using namespace std;

struct User {
    string username, password, role;
};

bool signup(string uname, string role);
bool login(string uname, string pass, string role);
void saveUsers(string filename, string role);
void loadUsers(string filename, string role);

#endif
