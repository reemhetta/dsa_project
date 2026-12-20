#ifndef ORDERLIST_H
#define ORDERLIST_H

#include <iostream>
#include "Order.h"
#include "Product.h"
using namespace std;

class OrderList
{
    private:
        struct OrderNode
        {
            Order order;
            OrderNode* next;

           OrderNode(const Order& o) : order(o), next(nullptr) {}
        };

        OrderNode* head;
        int nextID;
        friend class FileManager;  

    public: 
        OrderList();                    
        OrderList(const OrderList& other) = delete;         //preventing the compiler from creating a copy of the order list
        OrderList& operator=(const OrderList& other) = delete;
        ~OrderList();

        void insert(const Order& o);
        Order* search(int orderID) const;
        void displayAll() const;
        void displayByCustomer(int customerID) const;
        int countByCustomer(int customerID) const;
        int getNextID();
        bool purchase(ProductList& products, int customerID);
        bool returnOrder(ProductList& products, int customerID);
        void displayReceipt(int customerID, bool todayOnly) const;
};

#endif