// TransferOp.h
#ifndef TRANSFEROP_H
#define TRANSFEROP_H

#include <memory>
#include "Operation.h"
#include "Account.h"

class TransferOp : public Operation {
private:
    std::weak_ptr<Account> accountSrc;
    std::weak_ptr<Account> accountDest;
    double amount;

protected:
    void validate() override;
    void executeInternal(Bank& bank) override;

public:
    // Constructor
    TransferOp(const std::shared_ptr<Customer>& cust,
           const std::shared_ptr<Account>& src,
           const std::shared_ptr<Account>& dest,
           double amt);


    // Getter for account (optional but useful)
    std::shared_ptr<Account> getAccountSrc() const;
    std::shared_ptr<Account> getAccountDest() const;
    double getAmount() const;
};

#endif

