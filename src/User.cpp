// User.cpp
#include <string>
#include "User.h"
using namespace std;

// constructore
User::User(int id, std::string name): userID(id), userName(name){}

// getters
int User::getId() const {return userID;}
string User::getName() const {return userName;}