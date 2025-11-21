// Bank.h
#ifndef BANK_H
#define BANK_H

#include <memory>
#include <string>
#include <vector>
#include <map>

class User;
class Customer;
class Account;
class Transaction;
class Operation;

class Bank {
private:
    std::map<int, std::shared_ptr<User>> users;
    std::map<int, std::shared_ptr<Account>> accounts;
    std::vector<std::shared_ptr<Transaction>> transactions;

    int nextCustomerId = 1;
    int nextAccountId = 1;
    int nextTransactionId = 1;

public:
    Bank();
    virtual ~Bank() = default;

    // -------- User management --------
    std::shared_ptr<Customer> createCustomer(const std::string& name);
    std::shared_ptr<User> findCustomer(int id) const;

    // -------- Account management --------
    std::shared_ptr<Account> createSavingsAccount(
        const std::shared_ptr<Customer>& owner,
        double initialBalance);

    std::shared_ptr<Account> createCheckingAccount(
        const std::shared_ptr<Customer>& owner,
        double initialBalance);

    std::shared_ptr<Account> findAccount(int id) const;

    // -------- Transaction management --------
    std::shared_ptr<Transaction> createTransaction(
        const std::string& type,
        double amount,
        int srcId,
        int destId,
        double balanceAfter);

    void addTransaction(const std::shared_ptr<Transaction>& tx);
    const std::vector<std::shared_ptr<Transaction>>& getTransactions() const;

    // -------- Operation execution --------
    bool execute(Operation& op);

    // -------- Internal state updates --------
    void applyDeposit(const std::shared_ptr<Account>& acc, double amount);
    void applyWithdraw(const std::shared_ptr<Account>& acc, double amount);
    void applyTransfer(const std::shared_ptr<Account>& src,
                       const std::shared_ptr<Account>& dest,
                       double amount);
};

#endif
