// Account.cpp
#include <memory>
#include <string>
#include <vector>
#include <iostream>

#include "Account.h"
#include "Customer.h"
#include "Transaction.h"
using namespace std;

// protected functions
void Account::depositImpl(double amount){
    if (amount <= 0 ) {
        cout << "[Account] invalid amount " << amount << "\n";
    } else {
        accountBalance += amount;
        cout << "[Account] amount " << amount << " added\n";
    }
    
}

void Account::withdrawImpl(double amount) {
    if (amount > accountBalance || amount <= 0) {
        cout << "[Account] invalid amount " << amount << "\n";
    } else {
        accountBalance -= amount;
        cout << "[Account] amount " << amount << " withdrawed\n";
    }
}

// constructor
Account::Account(int id, double balance, const std::weak_ptr<Customer>& owner):
        accountID(id), accountBalance(balance), accountOwner(owner){}

// getters
int Account::getId() const {return accountID;}
double Account::getBalance() const {return accountBalance;}
shared_ptr<Customer> Account::getOwner() const {
    return accountOwner.lock();

}

const vector<shared_ptr<Transaction>>& Account::getTransactions() const {return accountTransactions;}

void Account::addTransaction(const shared_ptr<Transaction>& tx) {
    accountTransactions.push_back(tx);
}