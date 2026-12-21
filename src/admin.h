//
// Created by salma on 12/15/2026.
//

#ifndef DSA_PROJECT_ADMIN_H
#define DSA_PROJECT_ADMIN_H
#include <iostream>
#include "user.h"
#include "ProductList.h"
#include "OrderList.h"
#include "CustomerList.h"
using namespace std;

class admin : public user {
private:
    int adminID;

public:
    admin();
    admin(int id, string name, string pass);

    int getadminID() const;
    void display() const override;

    void displayAllProducts(ProductList& products) const;
    void addProduct(ProductList& products) const;
    void adjustProduct(ProductList& products) const;
    void deleteProduct(ProductList& products) const;
    void lowStockReport(ProductList& products) const;
    void customerOrderReport(OrderList& orders, CustomerList& customers) const;
};


#endif //DSA_PROJECT_ADMIN_H
