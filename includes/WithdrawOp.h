// WithdrawOp.h
#ifndef WITHDRAWOP_H
#define WITHDRAWOP_H

#include <memory>
#include "Operation.h"
#include "Account.h"

class WithdrawOp : public Operation {
private:
    std::weak_ptr<Account> account;
    double amount;

protected:
    void validate() override;
    void executeInternal(Bank& bank) override;

public:
    // Constructor
    WithdrawOp(const std::shared_ptr<Customer>& cust,
              const std::shared_ptr<Account>& acc,
              double amt);

    // Getter for account (optional but useful)
    std::shared_ptr<Account> getAccount() const;
    double getAmount() const { return amount; }
};

#endif

