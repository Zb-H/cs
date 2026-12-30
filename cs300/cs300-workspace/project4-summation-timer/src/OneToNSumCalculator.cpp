#include "OneToNSumCalculator.h"

#include <limits>
#include <stdexcept>

void OneToNSumCalculator::validateInput(long long n)
{
    if (n <= 0)
    {
        throw std::invalid_argument("n must be a positive integer");
    }

    // To test n * (n + 1) / 2 safely, divide the even factor first.
    // Explicitly avoid an overflow when computing n + 1.
    if (n == std::numeric_limits<long long>::max())
    {
        throw std::overflow_error("sum of 1 to n exceeds long long");
    }

    long long firstFactor = n;
    long long secondFactor = n + 1;
    if (firstFactor % 2 == 0)
    {
        firstFactor /= 2;
    }
    else
    {
        secondFactor /= 2;
    }

    if (firstFactor > std::numeric_limits<long long>::max() / secondFactor)
    {
        throw std::overflow_error("sum of 1 to n exceeds long long");
    }
}

long long OneToNSumCalculator::sumLinear(long long n)
{
    validateInput(n);

    long long total = 0;
    for (long long i = 1; i <= n; ++i)
    {
        total += i;
    }
    return total;
}

long long OneToNSumCalculator::sumQuadratic(long long n)
{
    validateInput(n);

    long long total = 0;
    // Count 1 + 2 + ... + n by incrementing once per inner iteration.
    // The nested loops execute n(n + 1)/2 times in total.
    for (long long i = 1; i <= n; ++i)
    {
        for (long long j = 0; j < i; ++j)
        {
            ++total;
        }
    }
    return total;
}

long long OneToNSumCalculator::sumConstant(long long n)
{
    validateInput(n);

    // Halve an even factor before multiplying to avoid intermediate
    // overflow even when n * (n + 1) itself would exceed long long.
    long long firstFactor = n;
    long long secondFactor = n + 1;
    if (firstFactor % 2 == 0)
    {
        firstFactor /= 2;
    }
    else
    {
        secondFactor /= 2;
    }
    return firstFactor * secondFactor;
}
