#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
using namespace std;

class Product{
private:

    string id;
    string name;
    double price;
    int stock;    // stock quantities
    char sizes[3]; // available sizes: 'S', 'M', 'L
    int sizeCount;

public:
    Product();
    Product(string id, string name, double price, int stock, string sizes = "-");

    //getters
    string getId() const;
    string getName() const;
    double getPrice() const;
    int getStock() const;
    string getSizes() const;  

    //setters
    void setName(const string &n);
    void setPrice(double p);
    void setStock(int s);
    void setSizes(const string &s);
   

    void display() const;
    bool hasSize(char s) const; // true for drinks false for pastries masalan
    double getSizeExtra(char s) const; // M and L sizes add extra to the receipt
};

#endif
