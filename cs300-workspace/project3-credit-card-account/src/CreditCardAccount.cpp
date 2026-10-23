#include "CreditCardAccount.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {
// Check for at least one non-whitespace character.
bool hasVisibleText(const std::string& text) {
    return std::any_of(text.begin(), text.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    });
}
}  // namespace

CreditCardAccount::CreditCardAccount(const std::string& customerName,
                                     const std::string& accountNumber)
    : customerName_(customerName),
      accountNumber_(accountNumber),
      head_(nullptr),
      transactionCount_(0) {
    if (!hasVisibleText(customerName_) || !hasVisibleText(accountNumber_)) {
        throw std::invalid_argument("Customer name and account number cannot be blank");
    }
}

CreditCardAccount::~CreditCardAccount() {
    clear();
}

CreditCardAccount::CreditCardAccount(const CreditCardAccount& other)
    : customerName_(other.customerName_),
      accountNumber_(other.accountNumber_),
      head_(nullptr),
      transactionCount_(0) {
    // Allocate separate nodes in the same order as the source chain.
    // A failure partway through must free everything allocated so far.
    Node** nextLocation = &head_;
    try {
        for (Node* current = other.head_; current != nullptr;
             current = current->next) {
            *nextLocation = new Node(current->transaction);
            nextLocation = &((*nextLocation)->next);
            ++transactionCount_;
        }
    } catch (...) {
        clear();
        throw;
    }
}

CreditCardAccount& CreditCardAccount::operator=(const CreditCardAccount& other) {
    if (this != &other) {
        // Copy-and-swap protects the original on allocation failure,
        // and frees its old nodes when the temporary is destroyed.
        CreditCardAccount temporary(other);
        swap(temporary);
    }
    return *this;
}

const std::string& CreditCardAccount::getCustomerName() const noexcept {
    return customerName_;
}

const std::string& CreditCardAccount::getAccountNumber() const noexcept {
    return accountNumber_;
}

void CreditCardAccount::purchase(double amount) {
    addTransaction(Transaction(Transaction::Type::Purchase, amount));
}

void CreditCardAccount::credit(double amount) {
    addTransaction(Transaction(Transaction::Type::Credit, amount));
}

void CreditCardAccount::addTransaction(const Transaction& transaction) {
    if (transactionCount_ == std::numeric_limits<std::size_t>::max()) {
        throw std::length_error("Too many transactions");
    }

    // Adding at the head takes O(1) time; transaction order does not matter.
    // Allocate first so an allocation failure leaves this object unchanged.
    Node* newNode = new Node(transaction, head_);
    head_ = newNode;
    ++transactionCount_;
}

double CreditCardAccount::getBalance() const {
    long double total = 0.0L;
    for (Node* current = head_; current != nullptr; current = current->next) {
        const double amount = current->transaction.getAmount();
        if (current->transaction.getType() == Transaction::Type::Purchase) {
            total += static_cast<long double>(amount);
        } else {
            total -= static_cast<long double>(amount);
        }
        if (!std::isfinite(total)) {
            throw std::overflow_error("Account balance exceeds numeric range");
        }
    }
    const double balance = static_cast<double>(total);
    if (!std::isfinite(balance)) {
        throw std::overflow_error("Account balance exceeds double range");
    }
    return balance;
}

std::vector<Transaction> CreditCardAccount::getTransactions() const {
    std::vector<Transaction> transactions;
    transactions.reserve(transactionCount_);

    for (Node* current = head_; current != nullptr; current = current->next) {
        transactions.push_back(current->transaction);
    }
    return transactions;
}

void CreditCardAccount::clear() noexcept {
    // Iterative cleanup avoids stack overflow on a long linked chain.
    while (head_ != nullptr) {
        Node* oldHead = head_;
        head_ = head_->next;
        oldHead->next = nullptr;
        delete oldHead;
    }
    transactionCount_ = 0;
}

void CreditCardAccount::swap(CreditCardAccount& other) noexcept {
    using std::swap;
    swap(customerName_, other.customerName_);
    swap(accountNumber_, other.accountNumber_);
    swap(head_, other.head_);
    swap(transactionCount_, other.transactionCount_);
}
