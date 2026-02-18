#include "../include/Customer.h"
#include <stdexcept>

Customer::Customer(int id_, std::string name_) : id(id_), name(std::move(name_)) {
    if (id <= 0) throw std::invalid_argument("Customer id must be positive");
}

void Customer::addAccount(const Account& account) {
    for (const auto& a : accounts)
        if (a.getId() == account.getId())
            throw std::runtime_error("Duplicate account id for this customer");
    accounts.push_back(account);
}

Account* Customer::findAccount(int accountId) {
    for (auto& a : accounts)
        if (a.getId() == accountId) return &a;
    return nullptr;
}

const Account* Customer::findAccount(int accountId) const {
    for (const auto& a : accounts)
        if (a.getId() == accountId) return &a;
    return nullptr;
}

void Customer::printReport(std::ostream& os) const {
    os << "Customer#" << id << " name=" << name << "\n";
    os << "Accounts:\n";
    for (const auto& a : accounts) {
        os << "  - ";
        a.printBalance(os);
    }
}
