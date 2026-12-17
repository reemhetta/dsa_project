
#ifndef PRODUCTLIST_H
#define PRODUCTLIST_H
#include <string>
#include "product.h"
using namespace std;

class ProductList
{
private:
    struct Node{
        Product data;
        Node *next;
        Node() : next(0) {}
        Node(const Product &p) : data(p), next(0) {}
    };

    Node *head;
    int nextId;
    string makeId(); 
    friend class FileManager;  
    
public:
    ProductList();
    ~ProductList();
   
    void addProduct(const Product &other); //adds an already created product object to the linked list
    string addProduct(const string& name, double price, int stock, const string& sizes);
    
    
    void displayAllProducts() const;
    void displayAvailableProducts() const;
    
    bool deleteProduct(const string& id);
    Product* searchProduct(const string& id);
   bool updateProduct(const string& id, const string& name, double price, int stock, const string& sizes);
 
};

#endif