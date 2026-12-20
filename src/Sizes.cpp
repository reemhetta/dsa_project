#include "Sizes.h"
#include <iostream>
#include <string>
#include <cctype>

using namespace std;


char chooseSize(const Product& p){

    string available = p.getSizes(); // str of available sizes for p product

    if (available == "-" ) return '-';

    cout << "Available sizes:\n";
    // list available sizes of p product and prices
    for ( int i = 0; i < available.length(); i++){
        cout << available[i] << " - " << ( p.getPrice() + p.getSizeExtra(available[i]) ) << " EGP" << endl;
    }

    while (1){
        
        cout << "Choose size: ";

        // take input from user
        string input;
        cin >> input;

        //ensure it's 1 char only
        if ( input.length() != 1 ) {
            cout << "Please enter just one letter.\n";
            continue;
        }
        
        // change to upper
        char choice = toupper(input[0]);
        
        // if size available return it
        if ( p.hasSize(choice)) return choice;

        // if size not available
        cout << "Size " << choice << " is not available for " << p.getName() <<" choose from: " << available << endl;



    }

}
