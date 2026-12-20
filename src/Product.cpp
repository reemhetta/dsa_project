#include "Product.h"
#include <iostream>
#include <iomanip>
#include <cctype>  


//constructor
Product::Product() : id(""), name(""), price(0), stock(0), sizeCount(0) {}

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

string Product::getSizes() const{
    if (sizeCount == 0){
         return "-";
    }  
     string text = "";
    for (int i = 0; i < sizeCount; i++){
        text += sizes[i];
    }    
    return text;
}


// Setters

void Product::setName(const string &n) { name = n; }
void Product::setPrice(double p)        { price = p; }
void Product::setStock(int s)           { stock = s; }

void Product::setSizes(const string &s)
{
    sizeCount = 0;                         
    if (s == "-") return;                  

    for (int i = 0; i < s.length() && i < 3; i++)
    {
        sizes[i] = toupper(s[i]);          
        sizeCount++;
    }
}





void Product::display() const{
    cout << left << setw(10) << id
         << setw(22) << name
         << setw(12) << fixed << setprecision(2) << price
         << setw(10) << stock
         << sizes << endl;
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
