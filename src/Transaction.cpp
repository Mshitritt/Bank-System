#include "Transaction.h"
#include <string>

Transaction::Transaction(int id,
                         const std::string& type,
                         double amount,
                         int src,
                         int dest,
                         double balanceAfter)
    : transactionID(id),
      type(type),
      amount(amount),
      srcAcc(src),
      destAcc(dest),
      balanceAfter(balanceAfter)
{
}

std::string Transaction::toString() const {
    return "Transaction #" + std::to_string(transactionID) +
           " [" + type +
           "] amount=" + std::to_string(amount) +
           " src=" + std::to_string(srcAcc) +
           " dest=" + std::to_string(destAcc) +
           " balanceAfter=" + std::to_string(balanceAfter);
}
