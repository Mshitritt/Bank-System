// TransferOp.cpp
#include <memory>
#include <iostream>
#include <stdexcept>
using namespace std;

#include "TransferOp.h"
#include "Operation.h"
#include "Account.h"
#include "Customer.h"
#include "Bank.h"

// constructor
TransferOp::TransferOp(const shared_ptr<Customer>& cust,
           const shared_ptr<Account>& src,
           const shared_ptr<Account>& dest,
           double amt): Operation(cust), accountSrc(src), accountDest(dest), amount(amt) {}

// protected functions
void TransferOp::validate() {
    // if (amount <= 0)
    //     throw runtime_error("[TransferOp] Amount must be > 0");

    // auto cust = getCustomer();
    // if (!cust)
    //     throw runtime_error("[TransferOp] Customer no longer exists");

    // auto src = accountSrc.lock();
    // auto dest = accountDest.lock();

    // if (!src)
    //     throw runtime_error("[TransferOp] Source account no longer exists");
    // if (!dest)
    //     throw runtime_error("[TransferOp] Destination account no longer exists");

    // // Customer must own ONLY the source account
    // if (src->getOwner()->getId() != cust->getId())
    //     throw runtime_error("[TransferOp] Customer does not own the source account");

    // // Destination account can belong to ANYONE

    // if (src->getBalance() < amount)
    //     throw runtime_error("[TransferOp] Insufficient funds in source account");

    // cout << "[TransferOp] Validation passed\n";
}


void TransferOp::executeInternal(Bank& bank) {
    auto src = accountSrc.lock();
    auto dest = accountDest.lock();

    if (!src || !dest)
        throw runtime_error("[TransferOp] Account lock failed during execution");

    bank.applyTransfer(src, dest, amount);

    cout << "[TransferOp] Executed transfer of "
         << amount
         << " from account " << src->getId()
         << " into account " << dest->getId() << "\n";
}

// Getter for account (optional but useful)
shared_ptr<Account> TransferOp::getAccountSrc() const{
    return accountSrc.lock();
}
shared_ptr<Account> TransferOp::getAccountDest() const{
    return accountDest.lock();
}
double TransferOp::getAmount() const { 
    return amount; 
}