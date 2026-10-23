#ifndef PROJECT3_CREDIT_CARD_ACCOUNT_H
#define PROJECT3_CREDIT_CARD_ACCOUNT_H

#include "Transaction.h"

#include <cstddef>
#include <string>
#include <vector>

/**
 * Credit card account ADT backed by an owned singly linked chain.
 *
 * Invariants:
 * head_ owns the first node (or is nullptr for an empty account).
 * Each node owns its successor; no nodes are shared across accounts.
 * transactionCount_ equals the number of nodes in the chain.
 * Every transaction has a valid type and positive finite amount.
 *
 * Balance means outstanding charges: purchases add to it and credits
 * subtract from it. A negative balance means the customer has a credit.
 */
class CreditCardAccount {
public:
    /**
     * Initializes the account using client-supplied identifying data.
     * @pre name and account number must not be blank.
     * @post Account starts with zero transactions and a zero balance.
     * @throws std::invalid_argument for blank identifying data.
     */
    CreditCardAccount(const std::string& customerName,
                      const std::string& accountNumber);

    // Rule of Three: explicitly manage owned heap-allocated nodes.
    ~CreditCardAccount();
    CreditCardAccount(const CreditCardAccount& other);
    CreditCardAccount& operator=(const CreditCardAccount& other);

    const std::string& getCustomerName() const noexcept;
    const std::string& getAccountNumber() const noexcept;

    /**
     * @pre amount must be positive and finite.
     * @post Adds one purchase; the outstanding balance increases.
     * @throws std::invalid_argument for invalid amount.
     */
    void purchase(double amount);

    /**
     * @pre amount must be positive and finite.
     * @post Adds one credit; the outstanding balance decreases.
     * @throws std::invalid_argument for invalid amount.
     */
    void credit(double amount);

    /**
     * @return Purchases minus credits, or zero for an empty account.
     * @throws std::overflow_error if the result is not a finite double.
     */
    double getBalance() const;

    /**
     * @return All recorded transactions as independent values.
     * The returned order is newest first; callers must not rely on order.
     */
    std::vector<Transaction> getTransactions() const;

private:
    struct Node {
        Transaction transaction;
        Node* next;

        explicit Node(const Transaction& value, Node* nextNode = nullptr)
            : transaction(value), next(nextNode) {}
    };

    std::string customerName_;
    std::string accountNumber_;
    Node* head_;
    std::size_t transactionCount_;

    void addTransaction(const Transaction& transaction);
    void clear() noexcept;
    void swap(CreditCardAccount& other) noexcept;
};

#endif  // PROJECT3_CREDIT_CARD_ACCOUNT_H
