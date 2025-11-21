// Customer.h
/* 
Customer is responsible for storing the relationship.
BankSystem is responsible for managing the relationship.
*/
#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <vector>
#include <memory>
#include <string>
#include "User.h"

class Account;

class Customer: public User{
friend class Bank;   // Only BankSystem can add accounts

private:
    std::vector<std::weak_ptr<Account>> customerAccounts;
    
    void addAccount(std::shared_ptr<Account> acc);

public:
    // constructor
    Customer(int id, const std::string& name);

    // functions 
    std::vector<std::shared_ptr<Account>> getAccounts() const;
    std::shared_ptr<Account> getAccountById(int id) const;


};

#endif
