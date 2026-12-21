
#ifndef PRODUCTLIST_H
#define PRODUCTLIST_H
#include <string>
#include "Product.h"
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
    bool sizesAreValid(const string& sizes) const;

    friend class FileManager; 

    
public:
    ProductList();
    ~ProductList();
   
    void addProduct(const Product &other); //adds an already created product object to the linked list
    void addProduct(const string& name, double price, int stock, const string& sizes);
    
    Product* searchProduct(const string& id);

    
    void displayAllProducts() const;
    void displayAvailableProducts() const;
    
    bool deleteProduct(const string& id);
    
 
    void updateName(const string& id, const string& newName);
    void updatePrice(const string& id, double newPrice);
    void updateStock(const string& id, int newStock);
    void updateSizes(const string& id, const string& newSizes);

    void displayLowStock(int threshold) const;
};

#endif
