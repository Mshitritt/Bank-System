// CheckingAccount.cpp
#include <memory>
#include <string>
#include <iostream>
using namespace std;

#include "CheckingAccount.h"

CheckingAccount::CheckingAccount(int id, double balance, const std::weak_ptr<Customer>& owner): 
                Account(id, balance, owner) {}
        
string CheckingAccount::getAccountType() const {return "CheckingAccount";}

