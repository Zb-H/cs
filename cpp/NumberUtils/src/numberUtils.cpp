#include "numberUtils.h"
#include <stdexcept>
#include <sstream>
#include <cmath>

double parseNum(const std::string& input){
    std::stringstream ss(input);
    double num;

    if(!((ss >> num) && (ss >> std::ws).eof())){
        throw std::invalid_argument("input must be a number!");
    }
    return num;
}

int parseInt(double num){
    if(!(std::trunc(num) == num &&        // num = num(truncation towards 0)
            std::isfinite(num))){     // not infinite
            throw std::invalid_argument("input must be an integer");
        }
    return (int)num;
}

bool isEven(int num){
    return num % 2 == 0;
}

bool isPositive(int num){
    return !(num < 0);
}

bool isPrime(int num){
    if(num < 4){
        return num > 1;
    }
    if(!(isEven(num))){
        for(int i = 3; i <= num / i; i += 2){
            if(num % i == 0){
                return false;
            }
        }
        return true;
    }
    return false;             
}

long long factorial(int num){
    if(!(isPositive(num))){
        throw std::invalid_argument("factorial cant deal with negetive number");
    }

    if(num > 20){
        throw std::overflow_error("factorial overflow");
    }

    if(num == 1 || num == 0){       // 0!=1 1!=1
        return 1;
    }

    return num * factorial(num -1); // n! = n*(n-1)!
}

int max(int a, int b){
    return (a > b)? a : b;
}

int min(int a, int b){
    return (a < b)? a : b;
}

int gcd(int a, int b){        //Euclidean Algorithm
    if(b == 0){
        return a;
    }

    return gcd(b, a % b);
}

int lcm(int a, int b){
    if(a == 0 || b == 0){
        return 0;
    }
    return std::abs(a*b)/gcd(a,b);
}
