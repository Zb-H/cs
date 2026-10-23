#ifndef ONE_TO_N_SUM_CALCULATOR_H
#define ONE_TO_N_SUM_CALCULATOR_H

/**
 * @brief Three ways to calculate the sum 1 + 2 + ... + n.
 *
 * Every method requires n > 0, and every method returns long long.
 * Throws std::invalid_argument for n <= 0 and std::overflow_error
 * if the mathematical sum would not fit in a signed long long.
 */
class OneToNSumCalculator
{
public:
    /** @brief Sum using one loop: O(n) time, O(1) extra space. */
    static long long sumLinear(long long n);

    /** @brief Sum using nested loops: O(n^2) time, O(1) extra space. */
    static long long sumQuadratic(long long n);

    /** @brief Sum using arithmetic: O(1) time, O(1) extra space. */
    static long long sumConstant(long long n);

private:
    /** @brief Validate positivity and ensure the sum fits in long long. */
    static void validateInput(long long n);
};

#endif // ONE_TO_N_SUM_CALCULATOR_H
