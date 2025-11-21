// SavingsAccount.h
#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H

#include <memory>
#include <string>
#include "Account.h"

class SavingsAccount : public Account {
public:
    // Constructor
    SavingsAccount(int id, double balance, const std::weak_ptr<Customer>& owner);

    // Destructor (defaulted)
    virtual ~SavingsAccount() = default;

    // Must override base class pure virtual method
    std::string getAccountType() const override;

    // No depositImpl(), withdrawImpl(), or addTransaction() overrides here!
    // These are inherited from Account (protected) and should not be public.
};

#endif

