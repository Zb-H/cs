#include <iostream>
#include "increment.h"

using namespace std;

int main(){
    
    int a = 0;
    cout << "enter an int: " << endl;

    cin >> a; 
    increment(a);
    cout << a << endl;
    return 0;
}