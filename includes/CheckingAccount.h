// CheckingAccount.h
#ifndef CHECKINGACCOUNT_H
#define CHECKINGACCOUNT_H

#include <memory>
#include <string>
#include "Account.h"

class CheckingAccount : public Account {
public:
    // Constructor
    CheckingAccount(int id, double balance, const std::weak_ptr<Customer>& owner);

    // Destructor (defaulted)
    virtual ~CheckingAccount() = default;

    // Must override base class pure virtual method
    std::string getAccountType() const override;

    // No depositImpl(), withdrawImpl(), or addTransaction() overrides here!
    // These are inherited from Account (protected) and should not be public.
};

#endif

