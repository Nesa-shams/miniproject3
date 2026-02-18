#pragma once
#include <string>
#include <iostream>

class BankSystem;

class Account {
public:
    enum class Type { SAVINGS, CHECKING, CREDIT };

private:
    int id{0};
    std::string ownerName;
    double balance{0.0};
    Type type{Type::SAVINGS};

    friend class BankSystem;

    double minBalanceRule() const;
    double withdrawLimitRule() const;

public:
    Account() = default;
    Account(int id, std::string ownerName, double balance, Type type);

    int getId() const { return id; }
    const std::string& getOwnerName() const { return ownerName; }
    Type getType() const { return type; }

    void deposit(double amount);
    void withdraw(double amount);
    void transfer(Account& to, double amount);
    void printBalance(std::ostream& os = std::cout) const;
};
