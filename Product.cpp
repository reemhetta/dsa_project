#include "product.h"
#include <iostream>
#include <iomanip>
#include <cctype>  
//------------------------------ Product ----------------------------------

//constructor
Product::Product() : id(""), name(""), price(0), stock(0), sizeCount(0) {}

Product::Product(string id, string name, double price, int stock, string sizes){
    this->id = id;          
    this->price = price;
    this->stock = stock;
    setSizes(sizes);         
}

// Getters
string Product::getId() const   { return id; }
string Product::getName() const { return name; }
double Product::getPrice() const{ return price; }
int Product::getStock() const   { return stock; }
int Product::getSizeCount() const { return sizeCount; }

char Product::getSize(int index) const{
    if (index < 0 || index >= sizeCount) {
        return '\0';
     }
    return sizes[index];
}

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


bool Product::addSize(char s)
{
    s = toupper(s);
    if (s != 'S' && s != 'M' && s != 'L') return false;   
    if (sizeCount >= 3) return false;                      
    if (hasSize(s)) return false;                           
    sizes[sizeCount] = s;
    sizeCount++;
    return true;
}

void Product::clearSizes() { sizeCount = 0; }


void Product::display() const{
    cout << left << setw(10) << id
         << setw(22) << name
         << setw(12) << fixed << setprecision(2) << price
         << setw(10) << stock
         << sizes << endl;
}


void Product::setSizes(const string &s)
{
    clearSizes();                       // start with no sizes
    if (s == "-") return;               // "-" means no sizes
    for (size_t i = 0; i < s.length(); i++)
        addSize(s[i]);                  // add each letter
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