#pragma once
#include <string>
#include <iostream>

class Transaction {
public:
    enum class Type { DEPOSIT, WITHDRAWAL, TRANSFER };

private:
    int id{0};
    Type type{Type::DEPOSIT};
    double amount{0.0};
    std::string timestamp;

public:
    Transaction() = default;
    Transaction(int id, Type type, double amount, std::string timestamp);

    bool operator==(const Transaction& other) const;
    Transaction operator+(const Transaction& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Transaction& t);
};
