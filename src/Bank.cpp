// Bank.cpp
#include <memory>
#include <string>
#include <vector>
#include <map>
#include <iostream>
using namespace std;

#include "Bank.h"
#include "User.h"
#include "Customer.h"
#include "Account.h"
#include "SavingsAccount.h"
#include "CheckingAccount.h"
#include "Transaction.h"
#include "Operation.h"

// constructor
Bank::Bank(){}

// User management
shared_ptr<Customer> Bank::createCustomer(const string& name) {
    auto cust = make_shared<Customer>(nextCustomerId, name);

    users[nextCustomerId] = cust;

    cout << "[Bank] created a new customer: id = "
         << nextCustomerId << " name = " << name << "\n";

    ++nextCustomerId;

    return cust;
}


std::shared_ptr<User> Bank::findCustomer(int id) const {
    auto it = users.find(id);
    if (it == users.end()) {
        return nullptr;
    }
    return it->second;
}

// Account management
shared_ptr<Account> Bank::createSavingsAccount(
        const shared_ptr<Customer>& owner,
        double initialBalance) 
        {
            auto cust = make_shared<SavingsAccount>(nextAccountId, initialBalance, owner);

            accounts[nextAccountId] = cust;
            cout << "[Bank] created a new SavingsAccount: id = "
                << nextAccountId << " balance = " << initialBalance 
                << " owner = " << owner->getName() << "\n";

            ++nextAccountId;
            owner->addAccount(cust);

            return cust;
        }

shared_ptr<Account> Bank::createCheckingAccount(
        const shared_ptr<Customer>& owner,
        double initialBalance) 
        {
            auto cust = make_shared<CheckingAccount>(nextAccountId, initialBalance, owner);

            accounts[nextAccountId] = cust;
            cout << "[Bank] created a new CheckingAccount: id = "
                << nextAccountId << " balance = " << initialBalance 
                << " owner = " << owner->getName() << "\n";

            ++nextAccountId;
            owner->addAccount(cust);

            return cust;
        }

shared_ptr<Account> Bank::findAccount(int id) const {
    auto it = accounts.find(id);

    if (it == accounts.end()){
        return nullptr;
    }
    return it->second;
}

// transactions
const vector<shared_ptr<Transaction>>& Bank::getTransactions() const {
        return transactions;
    }

void Bank::addTransaction(const std::shared_ptr<Transaction>& tx){
    transactions.push_back(tx);
    cout << "[Bank] added transaction\n";
}

std::shared_ptr<Transaction> Bank::createTransaction(
        const std::string& type,
        double amount,
        int srcId,
        int destId,
        double balanceAfter)
{
    auto tx = std::make_shared<Transaction>(
        nextTransactionId++,
        type,
        amount,
        srcId,
        destId,
        balanceAfter
    );

    return tx;
}

// operations
bool Bank::execute(Operation& op) {
    try {
        op.validate();            // Step 1: check rules
        op.executeInternal(*this); // Step 2: perform the action
        return true;              // Success
    } 
    catch (const std::exception& e) {
        std::cerr << "[Bank] Operation failed: " << e.what() << "\n";
        return false;             // Validation or execution failed
    }
}
void Bank::applyDeposit(const shared_ptr<Account>& acc, double amount) {
    acc->depositImpl(amount);

    auto tx = createTransaction("DEPOSIT", amount,
                                acc->getId(), -1,
                                acc->getBalance());

    acc->addTransaction(tx);
    transactions.push_back(tx);
}

void Bank::applyWithdraw(const shared_ptr<Account>& acc, double amount){
    acc->withdrawImpl(amount);

    auto tx = createTransaction("WITHDRAW", amount,
                                acc->getId(), -1,
                                acc->getBalance());

    acc->addTransaction(tx);
    transactions.push_back(tx);

}

void Bank::applyTransfer(const std::shared_ptr<Account>& src,
                       const std::shared_ptr<Account>& dest,
                       double amount){
                        applyWithdraw(src, amount);
                        applyDeposit(dest, amount);
                       
                    }


