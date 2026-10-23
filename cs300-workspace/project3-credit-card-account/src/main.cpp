#include "CreditCardAccount.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

int main() {
    try {
        // Demonstrate realistic activity on a sample account.
        CreditCardAccount account("Sample Customer", "0000-1234");
        account.purchase(35.50);
        account.purchase(14.25);
        account.credit(10.00);
        account.purchase(50.25);
        account.credit(5.00);

        // Aggregate statistics are calculated by the client, using the ADT's
        // returned transactions; the linked nodes remain private.
        const std::vector<Transaction> transactions = account.getTransactions();
        long double purchaseTotal = 0.0L;
        std::size_t purchaseCount = 0;
        std::size_t creditCount = 0;

        for (const Transaction& transaction : transactions) {
            if (transaction.getType() == Transaction::Type::Purchase) {
                purchaseTotal += transaction.getAmount();
                ++purchaseCount;
            } else {
                ++creditCount;
            }
        }

        // An empty set of purchases has average 0.00 by project convention.
        const double averagePurchase = purchaseCount == 0
            ? 0.0
            : static_cast<double>(purchaseTotal / purchaseCount);
        if (!std::isfinite(averagePurchase)) {
            throw std::overflow_error("Average purchase exceeds numeric range");
        }

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Credit Card Account Demo\n";
        std::cout << "Customer: " << account.getCustomerName() << '\n';
        std::cout << "Account number: " << account.getAccountNumber() << '\n';
        std::cout << "Total transactions: " << transactions.size() << '\n';
        std::cout << "Purchases: " << purchaseCount << '\n';
        std::cout << "Credits: " << creditCount << '\n';
        std::cout << "Average purchase amount: $" << averagePurchase << '\n';
        std::cout << "Outstanding balance: $" << account.getBalance() << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
