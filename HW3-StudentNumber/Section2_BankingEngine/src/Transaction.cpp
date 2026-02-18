#include "../include/Transaction.h"
#include <stdexcept>

Transaction::Transaction(int id_, Type type_, double amount_, std::string ts)
    : id(id_), type(type_), amount(amount_), timestamp(std::move(ts)) {
    if (id <= 0) throw std::invalid_argument("Transaction id must be positive");
    if (amount_ <= 0) throw std::invalid_argument("Transaction amount must be positive");
}

bool Transaction::operator==(const Transaction& other) const {
    return id == other.id && type == other.type &&
           amount == other.amount && timestamp == other.timestamp;
}

Transaction Transaction::operator+(const Transaction& other) const {
    if (type != other.type)
        throw std::invalid_argument("Cannot add transactions with different types");
    return Transaction(1, type, amount + other.amount, "AGGREGATED");
}

static const char* typeStr(Transaction::Type t) {
    switch (t) {
        case Transaction::Type::DEPOSIT: return "DEPOSIT";
        case Transaction::Type::WITHDRAWAL: return "WITHDRAWAL";
        case Transaction::Type::TRANSFER: return "TRANSFER";
    }
    return "UNKNOWN";
}

std::ostream& operator<<(std::ostream& os, const Transaction& t) {
    os << "TX#" << t.id << " [" << typeStr(t.type) << "] amount=" << t.amount
       << " time=" << t.timestamp;
    return os;
}
