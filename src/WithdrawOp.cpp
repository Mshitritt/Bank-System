// WithdrawOp.cpp
#include <memory>
#include <iostream>
#include <stdexcept>
using namespace std;

#include "WithdrawOp.h"
#include "Operation.h"
#include "Account.h"
#include "Customer.h"
#include "Bank.h"

// constructor
WithdrawOp::WithdrawOp(const std::shared_ptr<Customer>& cust,
              const std::shared_ptr<Account>& acc,
              double amt): Operation(cust), account(acc), amount(amt){}

// getters 
shared_ptr<Account> WithdrawOp::getAccount() const {
    return account.lock();
}


// protected functions --> apply local rules
void WithdrawOp::validate(){
    // Amount must be positive
    if (amount <= 0)
        throw runtime_error("[WithdrawOp] Amount must be > 0");

    // Customer must still exist
    auto cust = getCustomer();
    if (!cust)
        throw runtime_error("[WithdrawOp] Customer no longer exists");

    // Account must exist
    auto acc = account.lock();
    if (!acc)
        throw runtime_error("[WithdrawOp] Account no longer exists");

    // Account must belong to customer
    if (acc->getOwner()->getId() != cust->getId())
        throw runtime_error("[WithdrawOp] Customer does not own this account");

    // Future (Bank-wide rules):
    // bank.checkDailyLimit(cust, amount);
    // bank.checkFraudRules(acc, amount);

    cout << "[WithdrawOp] Validation passed\n";
}

void WithdrawOp::executeInternal(Bank& bank) {
    auto acc = account.lock();
    if (!acc)
        throw runtime_error("Account expired");

    bank.applyWithdraw(acc, amount);   

    cout << "[WithdrawOp] Executed withdraw of "
         << amount
         << " into account " << acc->getId() << "\n";
}
