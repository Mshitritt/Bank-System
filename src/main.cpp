#include <iostream>
#include <memory>

#include "Bank.h"
#include "Customer.h"
#include "Account.h"
#include "SavingsAccount.h"
#include "CheckingAccount.h"

#include "DepositOp.h"
#include "WithdrawOp.h"
#include "TransferOp.h"
#include "Transaction.h"

using namespace std;
// g++ -std=c++17 -Wall -Wextra -Iincludes src/*.cpp -o bank_app
int main() {

    Bank bank;

    cout << "\n=== Creating customers ===\n";
    auto alice = bank.createCustomer("Alice");
    auto bob   = bank.createCustomer("Bob");

    cout << "\n=== Creating accounts ===\n";
    auto accAlice = bank.createSavingsAccount(alice, 500);
    // alice->addAccount(accAlice);

    auto accBob = bank.createCheckingAccount(bob, 200);
    // bob->addAccount(accBob);

    cout << "\nInitial balances:\n";
    cout << "Alice account: " << accAlice->getBalance() << "\n";
    cout << "Bob account:   " << accBob->getBalance() << "\n\n";

    // 1. DepositOp
    cout << "\n=== Deposit 300 into Alice account ===\n";
    DepositOp dep(alice, accAlice, 300);
    bank.execute(dep);

    // 2. WithdrawOp
    cout << "\n=== Withdraw 100 from Alice account ===\n";
    WithdrawOp wd(alice, accAlice, 100);
    bank.execute(wd);

    // 3. TransferOp
    cout << "\n=== Transfer 200 from Alice → Bob ===\n";
    TransferOp tr(alice, accAlice, accBob, 200);
    bank.execute(tr);

    cout << "\n=== Final balances ===\n";
    cout << "Alice: " << accAlice->getBalance() << "\n";
    cout << "Bob:   " << accBob->getBalance() << "\n";

    cout << "\n=== All transactions in bank ===\n";
    for (const auto& tx : bank.getTransactions()) {
        cout << tx->toString() << "\n";
    }

    return 0;
}