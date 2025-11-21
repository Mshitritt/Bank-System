// Operation.cpp
#include <memory>
#include <string>
#include <chrono>
#include <iostream>

#include "Operation.h"

// Constructor
Operation::Operation(const std::shared_ptr<Customer>& cust)
    : customer(cust),
      timestamp(std::chrono::system_clock::now()){}

void Operation::execute(Bank& bank){
    validate();
    executeInternal(bank);
}

std::shared_ptr<Customer> Operation::getCustomer() {
        return customer;
    }

