#include "Product.h"
#include <iostream>
#include <iomanip>
#include <cctype>  


//constructor
Product::Product() : id(""), name(""), price(0), stock(0), sizes("-") {}

Product::Product(string id, string name, double price, int stock, string sizes){
   
    this->id = id;   
    this-> name = name;       
    this->price = price;
    this->stock = stock;
    setSizes(sizes);      
}


// Getters
string Product::getId() const   { return id; }
string Product::getName() const { return name; }
double Product::getPrice() const{ return price; }
int Product::getStock() const   { return stock; }
string Product::getSizes() const { return sizes; }


// Setters
void Product::setName(const string &n) { name = n; }
void Product::setPrice(double p){ price = p; }
void Product::setStock(int s){ stock = s; }
void Product::setSizes(const string &s){
    sizes = s;
    for (int i = 0; i < sizes.length(); i++)
        sizes[i] = toupper(sizes[i]);
}


void Product::display() const{
    cout << left << setw(10) << id
         << setw(22) << name
         << setw(12) << fixed << setprecision(2) << price
         << setw(10) << stock
         << sizes <<  "\n";
}




bool Product::hasSize(char s) const
{

    if (sizes == "-") return false;

    for ( int i = 0; i < sizes.length(); i++){
        if ( sizes[i] == s ) return true;
    }

    return false;
}

double Product::getSizeExtra(char s) const
{
    switch (s) {

        case 'S':
            return 0;
        case 'M':
            return 15;
        case 'L':
            return 30;
        default:
            return 0;
    
    }
}
