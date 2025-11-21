//Operation.h

#ifndef OPERATION_H
#define OPERATION_H

#include <memory>
#include <string>
#include <chrono>

class Customer;
class Bank;  // forward declaration only!

class Operation {
    friend class Bank;
private:
    std::shared_ptr<Customer> customer;
    std::chrono::system_clock::time_point timestamp;

protected:
    virtual void validate() = 0;
    virtual void executeInternal(Bank& bank) = 0;

public:
    // Constructor
    Operation(const std::shared_ptr<Customer>& cust);

    // Virtual destructor (required!)
    virtual ~Operation() = default;

    // Unified execution interface
    void execute(Bank& bank);
    

    // Getter
    std::shared_ptr<Customer> getCustomer();
};

#endif


