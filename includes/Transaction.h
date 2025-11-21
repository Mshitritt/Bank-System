#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction {
private:
    int transactionID;
    std::string type;
    double amount;
    int srcAcc;
    int destAcc;
    double balanceAfter;

public:
    Transaction(int id,
                const std::string& type,
                double amount,
                int src,
                int dest,
                double balanceAfter);

    // getters
    int getId() const { return transactionID; }
    const std::string& getType() const { return type; }
    double getAmount() const { return amount; }
    int getSrcAccount() const { return srcAcc; }
    int getDestAccount() const { return destAcc; }
    double getBalanceAfter() const { return balanceAfter; }

    // helper for printing
    std::string toString() const;
};

#endif
