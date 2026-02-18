#pragma once
#include <vector>
#include <string>
#include <iostream>
#include "Customer.h"
#include "Transaction.h"

class BankSystem {
private:
    std::vector<Customer> customers;
    std::vector<Transaction> transactions;
    int nextTxId{1};

    std::string makeTimestamp() const;
    void record(Transaction::Type type, double amount);

public:
    static int totalAccounts;

    Customer& addCustomer(int id, const std::string& name);
    Customer* findCustomer(int id);

    void createAccount(int customerId, int accountId, const std::string& ownerName,
                       double initialBalance, Account::Type type);

    void deposit(int customerId, int accountId, double amount);
    void withdraw(int customerId, int accountId, double amount);
    void transfer(int fromCustomerId, int fromAccountId, int toCustomerId, int toAccountId, double amount);

    void printReport(std::ostream& os = std::cout) const;
};
