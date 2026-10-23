#include "OneToNSumCalculator.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{
constexpr int kRunsPerMethod = 5;

// This observable assignment prevents the result of a timed call
// from being discarded. It happens OUTSIDE the timed interval.
volatile long long observedResult = 0;

struct Measurement
{
    long long sum;
    long long medianNanoseconds;
};

// Each of the five measurements times only the summing function.
// Using the median reduces the effect of a few unusually slow runs.
Measurement measure(long long (*sumFunction)(long long), long long n)
{
    std::array<long long, kRunsPerMethod> times{};
    long long expectedSum = 0;

    for (int run = 0; run < kRunsPerMethod; ++run)
    {
        const auto start = std::chrono::steady_clock::now();
        const long long result = sumFunction(n);
        const auto end = std::chrono::steady_clock::now();

        observedResult = result;
        if (run == 0)
        {
            expectedSum = result;
        }
        else if (result != expectedSum)
        {
            throw std::logic_error("different results across timing runs");
        }

        times[run] = std::chrono::duration_cast<std::chrono::nanoseconds>(
            end - start).count();
    }

    std::sort(times.begin(), times.end());
    return {expectedSum, times[kRunsPerMethod / 2]};
}

long long readPositiveNumber(const std::string& prompt,
                             bool hasDefault = false,
                             long long defaultValue = 1)
{
    std::cout << prompt;
    std::string input;
    if (!std::getline(std::cin, input))
    {
        throw std::runtime_error("input ended unexpectedly");
    }

    if (hasDefault && input.find_first_not_of(" \t\r\n") == std::string::npos)
    {
        return defaultValue;
    }

    std::istringstream reader(input);
    long long number = 0;
    std::string trailing;
    if (!(reader >> number) || (reader >> trailing) || number <= 0)
    {
        throw std::invalid_argument("please enter a positive integer");
    }
    return number;
}
} // namespace

int main(int argc, char* argv[])
{
    try
    {
        if (argc > 2)
        {
            std::cerr << "Usage: summation_timer [output.csv]\n";
            return 1;
        }

        const std::string outputPath = (argc == 2)
                                           ? argv[1]
                                           : "timing_results.csv";
        const long long maxN = readPositiveNumber("Enter maxN: ");
        const long long increment = readPositiveNumber(
            "Enter increment (press Enter for 1): ", true, 1);

        std::ofstream output(outputPath);
        if (!output)
        {
            throw std::runtime_error("cannot open CSV for writing: " + outputPath);
        }
        output << "n,linear sum,linear time (ns),quadratic sum,quadratic time (ns),"
                  "constant sum,constant time (ns)\n";

        std::cout << "Recording 5 runs per function; writing " << outputPath << "\n";
        for (long long n = 1; n <= maxN;)
        {
            const auto linear = measure(&OneToNSumCalculator::sumLinear, n);
            const auto quadratic = measure(&OneToNSumCalculator::sumQuadratic, n);
            const auto constant = measure(&OneToNSumCalculator::sumConstant, n);

            if (linear.sum != quadratic.sum || linear.sum != constant.sum)
            {
                throw std::logic_error("the summation methods disagree");
            }

            output << n << ',' << linear.sum << ',' << linear.medianNanoseconds
                   << ',' << quadratic.sum << ',' << quadratic.medianNanoseconds
                   << ',' << constant.sum << ',' << constant.medianNanoseconds << '\n';
            if (!output)
            {
                throw std::runtime_error("failed to write timing data");
            }
            std::cout << "Measured n = " << n << '\n';

            // Avoid overflowing n when increment is extremely large.
            if (increment > maxN - n)
            {
                break;
            }
            n += increment;
        }

        output.close();
        if (!output)
        {
            throw std::runtime_error("failed to close CSV file");
        }
        std::cout << "Done. Saved " << outputPath << '\n';
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
