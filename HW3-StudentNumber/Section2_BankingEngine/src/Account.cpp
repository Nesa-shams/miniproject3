#include "../include/Account.h"
#include <stdexcept>

Account::Account(int id_, std::string owner, double bal, Type t)
    : id(id_), ownerName(std::move(owner)), balance(bal), type(t) {
    if (id <= 0) throw std::invalid_argument("Account id must be positive");
    if (bal < 0) throw std::invalid_argument("Initial balance cannot be negative");
}

double Account::minBalanceRule() const {
    if (type == Type::SAVINGS)  return 100.0;
    if (type == Type::CHECKING) return 0.0;
    if (type == Type::CREDIT)   return 0.0;
    return 0.0;
}

double Account::withdrawLimitRule() const {
    if (type == Type::SAVINGS)  return 5000.0;
    if (type == Type::CHECKING) return 10000.0;
    if (type == Type::CREDIT)   return 2000.0;
    return 0.0;
}

void Account::deposit(double amount) {
    if (amount <= 0) throw std::invalid_argument("Deposit amount must be positive");
    balance += amount;
}

void Account::withdraw(double amount) {
    if (amount <= 0) throw std::invalid_argument("Withdraw amount must be positive");
    if (amount > withdrawLimitRule()) throw std::runtime_error("Withdraw limit exceeded");
    if (balance - amount < minBalanceRule()) throw std::runtime_error("Insufficient funds / min balance rule");
    balance -= amount;
}

void Account::transfer(Account& to, double amount) {
    if (this == &to) throw std::runtime_error("Cannot transfer to same account");
    withdraw(amount);
    to.deposit(amount);
}

void Account::printBalance(std::ostream& os) const {
    os << "Account#" << id << " owner=" << ownerName << " balance=" << balance << "\n";
}
