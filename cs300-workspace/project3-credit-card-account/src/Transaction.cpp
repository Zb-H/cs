#include "Transaction.h"

#include <cmath>
#include <stdexcept>

Transaction::Transaction(Type type, double amount)
    : type_(type), amount_(amount) {
    // Reject invalid enum values and nonpositive or nonfinite amounts.
    if (type != Type::Purchase && type != Type::Credit) {
        throw std::invalid_argument("Invalid transaction type");
    }
    if (!std::isfinite(amount) || amount <= 0.0) {
        throw std::invalid_argument("Transaction amount must be positive and finite");
    }
}

Transaction::Type Transaction::getType() const noexcept {
    return type_;
}

double Transaction::getAmount() const noexcept {
    return amount_;
}
