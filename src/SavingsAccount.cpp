// SavingsAccount.cpp
#include <memory>
#include <string>
#include <iostream>
using namespace std;

#include "SavingsAccount.h"

SavingsAccount::SavingsAccount(int id, double balance, const std::weak_ptr<Customer>& owner): 
                Account(id, balance, owner) {}
        
string SavingsAccount::getAccountType() const {return "SavingsAccount";}
