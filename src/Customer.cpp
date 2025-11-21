//Customer.cpp
#include "Customer.h"
#include "Account.h"
#include <iostream>
using namespace std;

Customer::Customer(int id, const string& name)
    : User(id, name) {}

void Customer::addAccount(shared_ptr<Account> acc) {
    // Prevent duplicates
    for (auto& w : customerAccounts) {
        if (auto existing = w.lock()) {
            if (existing->getId() == acc->getId()) {
                cout << "[Customer] Account " << acc->getId()
                     << " already exists\n";
                return;
            }
        }
    }

    customerAccounts.push_back(acc);
    cout << "[Customer] Account " << acc->getId()
         << " added successfully\n";
}

// IMPORTANT: cannot return reference, must create new vector
vector<shared_ptr<Account>> Customer::getAccounts() const {
    vector<shared_ptr<Account>> result;
    result.reserve(customerAccounts.size());

    for (auto& w : customerAccounts) {
        if (auto acc = w.lock()) {
            result.push_back(acc); // strong ptr returned
        }
    }

    return result;
}

shared_ptr<Account> Customer::getAccountById(int id) const {
    for (auto& w : customerAccounts) {
        if (auto acc = w.lock()) {
            if (acc->getId() == id)
                return acc;
        }
    }

    cout << "[Customer] Account " << id << " not found\n";
    return nullptr;
}
