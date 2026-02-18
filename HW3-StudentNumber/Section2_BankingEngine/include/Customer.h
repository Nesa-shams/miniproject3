#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "Account.h"

class Customer {
private:
    int id{0};
    std::string name;
    std::vector<Account> accounts;

public:
    Customer() = default;
    Customer(int id, std::string name);

    int getId() const { return id; }
    const std::string& getName() const { return name; }

    void addAccount(const Account& account);
    Account* findAccount(int accountId);
    const Account* findAccount(int accountId) const;

    void printReport(std::ostream& os = std::cout) const;
};
