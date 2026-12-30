#include "calculater.h"
#include <iostream>
#include <string>

using namespace std;

int main(){
    string input;
    double a;
    double b;
    
    while(true){
        try{
            cout << "enter a number: " << endl;
            cin >> input;

            a = parseNum(input);

            cout << "Your input: " << a << endl;
            
            break;

        }catch(const exception& e){
            cerr << "Error: " << e.what() << endl;
        }
    }

    while(true){
        try{
            cout << "enter another number: " << endl;
            cin >> input;

            b = parseNum(input);

            cout << "Your input: " << b << endl;
            
            break;

        }catch(const exception& e){
            cerr << "Error: " << e.what() << endl;
        }
    }

    cout << add(a,b) << endl;
    cout << subtract(a,b) << endl;
    cout << multiply(a,b) << endl;
    try{
        cout << divide(a,b) << endl;
    }catch(const exception& e){
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}