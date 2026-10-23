#include "CreditCardAccount.h"

#include <cmath>
#include <cstddef>
#include <functional>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void requireNear(double actual, double expected, const std::string& message) {
    const double tolerance = 1e-9 * (1.0 + std::fabs(expected));
    require(std::isfinite(actual) && std::fabs(actual - expected) <= tolerance,
            message + " (incorrect numeric result)");
}

template <typename Exception, typename Callable>
void requireThrows(Callable action, const std::string& message) {
    try {
        action();
    } catch (const Exception&) {
        return;
    } catch (const std::exception& error) {
        throw std::runtime_error(message + ": wrong exception: " + error.what());
    }
    throw std::runtime_error(message + ": no exception thrown");
}

void testEmptyAccount() {
    const CreditCardAccount account("Alice Jones", "00001234");
    require(account.getCustomerName() == "Alice Jones", "wrong customer name");
    require(account.getAccountNumber() == "00001234", "leading zeros lost");
    require(account.getTransactions().empty(), "new account is not empty");
    requireNear(account.getBalance(), 0.0, "new account balance");
}

void testIdentifierValidation() {
    requireThrows<std::invalid_argument>([] { CreditCardAccount bad("", "A1"); },
                                         "empty name must be rejected");
    requireThrows<std::invalid_argument>([] { CreditCardAccount bad(" \t ", "A1"); },
                                         "whitespace-only name must be rejected");
    requireThrows<std::invalid_argument>([] { CreditCardAccount bad("Alice", ""); },
                                         "empty account number must be rejected");
    requireThrows<std::invalid_argument>([] { CreditCardAccount bad("Alice", "\n "); },
                                         "whitespace-only account number must be rejected");
    CreditCardAccount valid(" Mary Lee ", "AB-003");
    require(valid.getCustomerName() == " Mary Lee ", "valid name unexpectedly changed");
    require(valid.getAccountNumber() == "AB-003", "valid account number changed");
}

void testTransactionProperties() {
    Transaction purchase(Transaction::Type::Purchase, 5.25);
    Transaction credit(Transaction::Type::Credit, 3.50);
    require(purchase.getType() == Transaction::Type::Purchase, "purchase type incorrect");
    require(credit.getType() == Transaction::Type::Credit, "credit type incorrect");
    requireNear(purchase.getAmount(), 5.25, "purchase amount incorrect");
    requireNear(credit.getAmount(), 3.50, "credit amount incorrect");
}

void testTransactionTypeValidation() {
    requireThrows<std::invalid_argument>([] {
        Transaction invalid(static_cast<Transaction::Type>(100), 1.0);
    }, "invalid enum type accepted");
}

void testPurchaseOnly() {
    CreditCardAccount account("P", "1");
    account.purchase(10.25);
    account.purchase(20.75);
    requireNear(account.getBalance(), 31.0, "purchase total incorrect");
    const auto transactions = account.getTransactions();
    require(transactions.size() == 2, "purchase record count incorrect");
    for (const auto& transaction : transactions) {
        require(transaction.getType() == Transaction::Type::Purchase,
                "incorrect purchase transaction type");
    }
}

void testCreditsOnly() {
    CreditCardAccount account("P", "1");
    account.credit(25.0);
    account.credit(5.0);
    requireNear(account.getBalance(), -30.0, "credit balance incorrect");
    const auto transactions = account.getTransactions();
    require(transactions.size() == 2, "credit record count incorrect");
    for (const auto& transaction : transactions) {
        require(transaction.getType() == Transaction::Type::Credit,
                "incorrect credit transaction type");
    }
}

void testMixedActivity() {
    CreditCardAccount account("P", "1");
    account.purchase(200.0);
    account.credit(35.0);
    account.purchase(8.75);
    account.credit(3.25);
    require(account.getTransactions().size() == 4, "mixed transaction count incorrect");
    requireNear(account.getBalance(), 170.50, "mixed balance incorrect");
}

void testExactlyZeroBalance() {
    CreditCardAccount account("P", "1");
    account.purchase(1.0);
    account.credit(1.0);
    requireNear(account.getBalance(), 0.0, "equal purchase and credit must cancel");
    require(account.getTransactions().size() == 2, "zero balance lost transactions");
}

void testRejectNonpositivePurchases() {
    CreditCardAccount account("P", "1");
    requireThrows<std::invalid_argument>([&] { account.purchase(0.0); },
                                         "zero purchase accepted");
    requireThrows<std::invalid_argument>([&] { account.purchase(-0.01); },
                                         "negative purchase accepted");
    requireThrows<std::invalid_argument>([&] { account.purchase(-0.0); },
                                         "negative zero purchase accepted");
    require(account.getTransactions().empty(), "invalid purchases changed account");
}

void testRejectNonpositiveCredits() {
    CreditCardAccount account("P", "1");
    requireThrows<std::invalid_argument>([&] { account.credit(0.0); },
                                         "zero credit accepted");
    requireThrows<std::invalid_argument>([&] { account.credit(-1.0); },
                                         "negative credit accepted");
    require(account.getTransactions().empty(), "invalid credits changed account");
}

void testRejectNonfinitePurchases() {
    CreditCardAccount account("P", "1");
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double inf = std::numeric_limits<double>::infinity();
    requireThrows<std::invalid_argument>([&] { account.purchase(nan); },
                                         "NaN purchase accepted");
    requireThrows<std::invalid_argument>([&] { account.purchase(inf); },
                                         "+infinity purchase accepted");
    requireThrows<std::invalid_argument>([&] { account.purchase(-inf); },
                                         "-infinity purchase accepted");
    require(account.getTransactions().empty(), "invalid purchases changed account");
}

void testRejectNonfiniteCredits() {
    CreditCardAccount account("P", "1");
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double inf = std::numeric_limits<double>::infinity();
    requireThrows<std::invalid_argument>([&] { account.credit(nan); },
                                         "NaN credit accepted");
    requireThrows<std::invalid_argument>([&] { account.credit(inf); },
                                         "+infinity credit accepted");
    requireThrows<std::invalid_argument>([&] { account.credit(-inf); },
                                         "-infinity credit accepted");
    require(account.getTransactions().empty(), "invalid credits changed account");
}

void testRejectedTransactionIsAtomic() {
    CreditCardAccount account("P", "1");
    account.purchase(12.0);
    requireThrows<std::invalid_argument>([&] { account.credit(-6.0); },
                                         "negative credit not rejected");
    requireNear(account.getBalance(), 12.0, "invalid action changed existing balance");
    require(account.getTransactions().size() == 1, "invalid action added a record");
}

void testReturnedVectorIsIndependent() {
    CreditCardAccount account("P", "1");
    account.purchase(15.0);
    auto originalSnapshot = account.getTransactions();
    originalSnapshot.clear();
    require(account.getTransactions().size() == 1, "clearing vector cleared the account");
    requireNear(account.getBalance(), 15.0, "clearing vector changed balance");
}

void testAveragePurchaseCalculation() {
    CreditCardAccount account("P", "1");
    account.purchase(20.0);
    account.credit(500.0);
    account.purchase(40.0);
    account.purchase(60.0);
    double sum = 0.0;
    std::size_t count = 0;
    for (const Transaction& transaction : account.getTransactions()) {
        if (transaction.getType() == Transaction::Type::Purchase) {
            sum += transaction.getAmount();
            ++count;
        }
    }
    require(count == 3, "credits mistakenly counted as purchases");
    requireNear(sum / static_cast<double>(count), 40.0, "average purchase incorrect");
}

void testAverageWhenNoPurchases() {
    CreditCardAccount account("P", "1");
    account.credit(9.0);
    double sum = 0.0;
    std::size_t count = 0;
    for (const auto& transaction : account.getTransactions()) {
        if (transaction.getType() == Transaction::Type::Purchase) {
            sum += transaction.getAmount();
            ++count;
        }
    }
    const double average = count == 0 ? 0.0 : sum / static_cast<double>(count);
    requireNear(average, 0.0, "empty set of purchases should have zero average");
}

void testCopyConstructorCopiesEmptyAccount() {
    const CreditCardAccount source("Old owner", "0001");
    CreditCardAccount copy(source);
    require(copy.getCustomerName() == source.getCustomerName(), "name not copied");
    require(copy.getAccountNumber() == source.getAccountNumber(), "number not copied");
    require(copy.getTransactions().empty(), "copied empty account is not empty");
    copy.purchase(10.0);
    require(source.getTransactions().empty(), "source changed after copying");
}

void testCopyConstructorIsDeepCopy() {
    CreditCardAccount source("Owner", "100");
    source.purchase(12.0);
    source.credit(4.0);
    CreditCardAccount copy(source);
    requireNear(copy.getBalance(), 8.0, "copy balance incorrect");
    require(copy.getTransactions().size() == 2, "copy transaction count incorrect");
    source.purchase(99.0);
    requireNear(copy.getBalance(), 8.0, "copy aliases source's nodes");
    copy.credit(5.0);
    requireNear(source.getBalance(), 107.0, "source aliases copy's nodes");
    requireNear(copy.getBalance(), 3.0, "copy independent edits incorrect");
}

void testCopyOutlivesOriginal() {
    CreditCardAccount surviving("Placeholder", "000");
    {
        CreditCardAccount original("Original", "101");
        original.purchase(90.0);
        original.credit(10.0);
        surviving = original;
    }  // The original and all its nodes have been deleted.
    require(surviving.getCustomerName() == "Original", "assignment lost name");
    require(surviving.getAccountNumber() == "101", "assignment lost account number");
    requireNear(surviving.getBalance(), 80.0, "assigned account has dangling nodes");
    require(surviving.getTransactions().size() == 2, "assigned account lost nodes");
}

void testCopyAssignmentReplacesNonempty() {
    CreditCardAccount source("Source", "S1");
    source.purchase(12.0);
    source.credit(2.0);
    CreditCardAccount target("Target", "T1");
    target.purchase(300.0);
    target.purchase(400.0);
    CreditCardAccount& result = (target = source);
    require(&result == &target, "assignment should return *this");
    require(target.getCustomerName() == "Source", "assignment did not replace name");
    require(target.getAccountNumber() == "S1", "assignment did not replace number");
    requireNear(target.getBalance(), 10.0, "assignment did not replace old transactions");
    require(target.getTransactions().size() == 2, "assignment retained old nodes");
    source.purchase(99.0);
    requireNear(target.getBalance(), 10.0, "assignment performed shallow copy");
}

void testCopyAssignmentFromEmpty() {
    CreditCardAccount empty("Empty", "E0");
    CreditCardAccount target("Target", "T0");
    target.purchase(50.0);
    target = empty;
    require(target.getTransactions().empty(), "assignment from empty retained nodes");
    requireNear(target.getBalance(), 0.0, "assignment from empty left old balance");
    require(target.getCustomerName() == "Empty", "assignment from empty lost metadata");
}

void testSelfAssignment() {
    CreditCardAccount account("Owner", "22");
    account.purchase(31.0);
    account.credit(4.0);
    // Deliberately avoid a self-assignment compiler warning while testing it.
    CreditCardAccount* sameAccount = &account;
    account = *sameAccount;
    require(account.getTransactions().size() == 2, "self-assignment lost nodes");
    requireNear(account.getBalance(), 27.0, "self-assignment changed balance");
}

void testChainedAssignment() {
    CreditCardAccount first("First", "1");
    CreditCardAccount second("Second", "2");
    CreditCardAccount third("Third", "3");
    third.purchase(8.0);
    first = second = third;
    require(first.getCustomerName() == "Third", "chained assignment first metadata");
    require(second.getCustomerName() == "Third", "chained assignment second metadata");
    requireNear(first.getBalance(), 8.0, "chained assignment first balance");
    requireNear(second.getBalance(), 8.0, "chained assignment second balance");
    first.credit(3.0);
    requireNear(second.getBalance(), 8.0, "chained assignment shares nodes");
}

void testLargeChainAndIterativeDestruction() {
    constexpr int kCount = 10000;
    CreditCardAccount account("Large", "999");
    for (int i = 0; i < kCount; ++i) {
        account.purchase(1.0);
    }
    require(account.getTransactions().size() == kCount, "long chain count incorrect");
    requireNear(account.getBalance(), kCount, "long chain balance incorrect");
    CreditCardAccount copied(account);
    require(copied.getTransactions().size() == kCount, "long chain copy truncated");
    requireNear(copied.getBalance(), kCount, "long chain copy balance wrong");
    // Both 10,000-node lists are freed iteratively on function exit.
}

void testFractionalAmounts() {
    CreditCardAccount account("P", "1");
    account.purchase(0.10);
    account.purchase(0.20);
    account.credit(0.05);
    requireNear(account.getBalance(), 0.25, "fractional currency result incorrect");
}

void testBalanceOverflowDetected() {
    CreditCardAccount account("P", "1");
    const double max = std::numeric_limits<double>::max();
    account.purchase(max);
    account.purchase(max);
    requireThrows<std::overflow_error>([&] { (void)account.getBalance(); },
                                       "unrepresentable balance must be reported");
    require(account.getTransactions().size() == 2,
            "overflow detection should not delete transactions");
}

using Test = std::pair<const char*, void (*)()>;

}  // namespace

int main() {
    const std::vector<Test> tests = {
        {"Empty account and client data", testEmptyAccount},
        {"Validate name and account number", testIdentifierValidation},
        {"Transaction fields and enum", testTransactionProperties},
        {"Reject invalid transaction type", testTransactionTypeValidation},
        {"Purchase transactions", testPurchaseOnly},
        {"Credit transactions", testCreditsOnly},
        {"Mixed purchases and credits", testMixedActivity},
        {"Zero balance retains history", testExactlyZeroBalance},
        {"Reject zero/negative purchases", testRejectNonpositivePurchases},
        {"Reject zero/negative credits", testRejectNonpositiveCredits},
        {"Reject NaN/infinite purchases", testRejectNonfinitePurchases},
        {"Reject NaN/infinite credits", testRejectNonfiniteCredits},
        {"Invalid input cannot change account", testRejectedTransactionIsAtomic},
        {"Returned vector is independent", testReturnedVectorIsIndependent},
        {"Average purchase excludes credits", testAveragePurchaseCalculation},
        {"No purchases avoids divide-by-zero", testAverageWhenNoPurchases},
        {"Copy constructor handles empty chain", testCopyConstructorCopiesEmptyAccount},
        {"Copy constructor deep copy", testCopyConstructorIsDeepCopy},
        {"Copy survives destruction of source", testCopyOutlivesOriginal},
        {"Assignment frees old chain and deep copies", testCopyAssignmentReplacesNonempty},
        {"Assignment from empty account", testCopyAssignmentFromEmpty},
        {"Self-assignment", testSelfAssignment},
        {"Chained assignment", testChainedAssignment},
        {"Long-chain copy and cleanup", testLargeChainAndIterativeDestruction},
        {"Fractional amounts", testFractionalAmounts},
        {"Large balance overflow reporting", testBalanceOverflowDetected},
    };

    std::size_t passed = 0;
    for (const auto& test : tests) {
        try {
            test.second();
            ++passed;
            std::cout << "[PASS] " << test.first << '\n';
        } catch (const std::exception& error) {
            std::cerr << "[FAIL] " << test.first << ": " << error.what() << '\n';
        } catch (...) {
            std::cerr << "[FAIL] " << test.first << ": unknown exception\n";
        }
    }

    std::cout << "\nTests passed: " << passed << " / " << tests.size() << '\n';
    return passed == tests.size() ? 0 : 1;
}
