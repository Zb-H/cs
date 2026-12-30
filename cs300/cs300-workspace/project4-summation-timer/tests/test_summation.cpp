#include "OneToNSumCalculator.h"

#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace
{
int checks = 0;
int failures = 0;

void check(bool condition, const std::string& description)
{
    ++checks;
    if (!condition)
    {
        ++failures;
        std::cerr << "FAIL: " << description << '\n';
    }
}

template <typename ExceptionType>
void checkThrows(long long (*function)(long long),
                 long long n,
                 const std::string& description)
{
    bool correctException = false;
    try
    {
        (void)function(n);
    }
    catch (const ExceptionType&)
    {
        correctException = true;
    }
    catch (const std::exception&)
    {
        // A different exception does not satisfy the specification.
    }
    check(correctException, description);
}
} // namespace

int main()
{
    struct Example
    {
        long long n;
        long long sum;
    };
    constexpr std::array<Example, 6> examples{{
        {1, 1}, {2, 3}, {3, 6}, {5, 15}, {10, 55}, {100, 5050}
    }};
    constexpr std::array<long long (*)(long long), 3> functions{{
        &OneToNSumCalculator::sumLinear,
        &OneToNSumCalculator::sumQuadratic,
        &OneToNSumCalculator::sumConstant
    }};
    constexpr std::array<const char*, 3> names{{
        "sumLinear", "sumQuadratic", "sumConstant"
    }};

    for (std::size_t method = 0; method < functions.size(); ++method)
    {
        for (const Example& example : examples)
        {
            check(functions[method](example.n) == example.sum,
                  std::string(names[method]) + " n=" + std::to_string(example.n));
        }

        for (long long invalid : {0LL, -1LL, -20LL,
                                  std::numeric_limits<long long>::min()})
        {
            checkThrows<std::invalid_argument>(
                functions[method], invalid,
                std::string(names[method]) + " invalid n=" +
                    std::to_string(invalid));
        }

        // All three methods must reject an overflowing sum immediately.
        // Do not actually run O(n) or O(n^2) loops for very large valid n.
        const long long firstOverflowN = 4294967296LL;
        checkThrows<std::overflow_error>(
            functions[method], firstOverflowN,
            std::string(names[method]) + " first overflow n");
        checkThrows<std::overflow_error>(
            functions[method], std::numeric_limits<long long>::max(),
            std::string(names[method]) + " LLONG_MAX overflow");
    }

    // Exact largest n whose arithmetic sum fits a signed 64-bit long long.
    constexpr long long largestValidN = 4294967295LL;
    constexpr long long largestValidSum = 9223372034707292160LL;
    check(OneToNSumCalculator::sumConstant(largestValidN) == largestValidSum,
          "constant: largest valid n");
    check(OneToNSumCalculator::sumConstant(largestValidN - 1) < largestValidSum,
          "constant: just below overflow boundary");
    check(largestValidSum <= std::numeric_limits<long long>::max(),
          "largest valid sum fits long long");

    // A few additional values test agreement without excessive time cost.
    for (long long n : {7LL, 32LL, 128LL})
    {
        const long long expected = OneToNSumCalculator::sumConstant(n);
        check(OneToNSumCalculator::sumLinear(n) == expected,
              "linear agrees for n=" + std::to_string(n));
        check(OneToNSumCalculator::sumQuadratic(n) == expected,
              "quadratic agrees for n=" + std::to_string(n));
    }

    if (failures == 0)
    {
        std::cout << "PASS: all " << checks << " checks\n";
        return 0;
    }
    std::cerr << "FAIL: " << failures << " of " << checks << " checks failed\n";
    return 1;
}
