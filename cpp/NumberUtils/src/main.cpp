#include <iostream>
#include "numberUtils.h"

int main(){
    
    std::string input;
    double num = 0.0;
    int a = 0;
    int b = 0;
    while(true){
        try{
            std::cout << "enter a number: " << std::endl;
            std::cin >> input;

            num = parseNum(input);
            a = parseInt(num);
            std::cout << "Your input: " << a << std::endl;
            break;

        }catch(const std::exception& e){
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }

    std::cout << "even " << isEven(a) << std::endl;
    std::cout << "positive " << isPositive(a) << std::endl;
    std::cout << "prime " << isPrime(a) << std::endl;
    std::cout << "factorial " << factorial(a) << std::endl;

    while(true){
        try{
            std::cout << "enter another number: " << std::endl;
            std::cin >> input;

            num = parseNum(input);
            b = parseInt(num);
            
            std::cout << "Your input: " << b << std::endl;
            
            break;

        }catch(const std::exception& e){
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    std::cout << "even " << isEven(b) << std::endl;
    std::cout << "positive " << isPositive(b) << std::endl;
    std::cout << "prime " << isPrime(b) << std::endl;
    std::cout << "factorial " << factorial(b) << std::endl;

    std::cout << "max " << max(a,b) << std::endl;
    std::cout << "min " << min(a,b) << std::endl;
    std::cout << "gcd " << gcd(a,b) << std::endl;
    std::cout << "lcm " << lcm(a,b) << std::endl;


    return 0;
}