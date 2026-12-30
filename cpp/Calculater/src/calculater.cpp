#include "calculater.h"
#include <iostream>
#include <string>
#include <sstream>
/*
 * definition and implementation
 */
using namespace std;

double add(double a, double b){
    return a + b;
}

double subtract(double a, double b){
    return a - b;
}

double multiply(double a, double b){
    return a*b;
}

double divide(double a, double b){
    if(b == 0){
        //throw domain_error(to_string(a) + "cannot divided by zero!");
        ostringstream oss;
        oss << a << " cannot divided by zero!";
        throw domain_error(oss.str());    // istringstream read, ostringstream write, stringstream read and write
    }
    return a/b;
}

double parseNum(const string& input){
    stringstream ss(input);     // string stream
    double num;

    if(!((ss >> num) && (ss >> ws).eof())){ // ws = white space, eof = end of file
        throw invalid_argument("Input must be a number!");
    }
    return num;        // string to double
}