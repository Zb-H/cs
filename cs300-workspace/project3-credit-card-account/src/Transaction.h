#ifndef PROJECT3_TRANSACTION_H
#define PROJECT3_TRANSACTION_H

/**
 * Represents one credit card purchase or credit.
 * The amount is strictly positive; the type determines its effect on balance.
 */
class Transaction {
public:
    enum class Type { Purchase, Credit };

    /**
     * @pre amount must be finite and greater than zero; type must be valid.
     * @throws std::invalid_argument if a precondition is not satisfied.
     */
    Transaction(Type type, double amount);

    /** @return The transaction's type. */
    Type getType() const noexcept;

    /** @return The positive transaction amount. */
    double getAmount() const noexcept;

private:
    Type type_;
    double amount_;
};

#endif  // PROJECT3_TRANSACTION_H
