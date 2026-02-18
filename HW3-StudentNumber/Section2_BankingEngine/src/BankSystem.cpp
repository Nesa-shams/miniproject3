#include "../include/BankSystem.h"
#include <stdexcept>
#include <sstream>

int BankSystem::totalAccounts = 0;

std::string BankSystem::makeTimestamp() const {
    std::ostringstream oss;
    oss << "T" << (transactions.size() + 1);
    return oss.str();
}

void BankSystem::record(Transaction::Type type, double amount) {
    transactions.emplace_back(nextTxId++, type, amount, makeTimestamp());
}

Customer& BankSystem::addCustomer(int id, const std::string& name) {
    for (const auto& c : customers)
        if (c.getId() == id) throw std::runtime_error("Duplicate customer id");
    customers.emplace_back(id, name);
    return customers.back();
}

Customer* BankSystem::findCustomer(int id) {
    for (auto& c : customers)
        if (c.getId() == id) return &c;
    return nullptr;
}

void BankSystem::createAccount(int customerId, int accountId, const std::string& ownerName,
                               double initialBalance, Account::Type type) {
    auto* c = findCustomer(customerId);
    if (!c) throw std::runtime_error("Customer not found");
    c->addAccount(Account(accountId, ownerName, initialBalance, type));
    ++totalAccounts;
}

void BankSystem::deposit(int customerId, int accountId, double amount) {
    auto* c = findCustomer(customerId);
    if (!c) throw std::runtime_error("Customer not found");

    auto* a = c->findAccount(accountId);
    if (!a) throw std::runtime_error("Account not found");

    a->deposit(amount);
    record(Transaction::Type::DEPOSIT, amount);
}

void BankSystem::withdraw(int customerId, int accountId, double amount) {
    auto* c = findCustomer(customerId);
    if (!c) throw std::runtime_error("Customer not found");

    auto* a = c->findAccount(accountId);
    if (!a) throw std::runtime_error("Account not found");

    a->withdraw(amount);
    record(Transaction::Type::WITHDRAWAL, amount);
}

void BankSystem::transfer(int fromCustomerId, int fromAccountId, int toCustomerId, int toAccountId, double amount) {
    auto* c1 = findCustomer(fromCustomerId);
    auto* c2 = findCustomer(toCustomerId);
    if (!c1 || !c2) throw std::runtime_error("Customer not found");

    auto* from = c1->findAccount(fromAccountId);
    auto* to   = c2->findAccount(toAccountId);
    if (!from || !to) throw std::runtime_error("Account not found");

    from->transfer(*to, amount);
    record(Transaction::Type::TRANSFER, amount);
}

void BankSystem::printReport(std::ostream& os) const {
    os << "=== BankSystem Report ===\n";
    os << "Total Accounts: " << totalAccounts << "\n\n";

    os << "Customers:\n";
    for (const auto& c : customers) {
        c.printReport(os);
        os << "\n";
    }

    os << "Transactions:\n";
    for (const auto& t : transactions) {
        os << "  - " << t << "\n";
    }
}
