// Account.h
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <memory>
#include <string>
#include <vector>

class Customer;
class Transaction;

class Account {
    friend class Bank;

private:
    int accountID;
    double accountBalance;
    std::weak_ptr<Customer> accountOwner;
    std::vector<std::shared_ptr<Transaction>> accountTransactions;

protected:
    // Internal balance modifications, only for Operations via Bank
    // Customer → BankSystem → DepositOp → Account
    void depositImpl(double amount);
    void withdrawImpl(double amount);

    // Internal transaction logging
    void addTransaction(const std::shared_ptr<Transaction>& tx);

public:
    Account(int id, double balance, const std::weak_ptr<Customer>& owner);
    virtual ~Account() = default;

    // Abstract method to force derived classes to implement type info
    virtual std::string getAccountType() const = 0;

    // Getters
    int getId() const;
    double getBalance() const;
    std::shared_ptr<Customer> getOwner() const;

    // Read-only transaction history access (optional for later)
    const std::vector<std::shared_ptr<Transaction>>& getTransactions() const;
};

#endif


