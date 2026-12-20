#ifndef ORDER_H
#define ORDER_H

#include <iostream>
#include <string>
using namespace std;

class Order{

    private:
        int orderID;
        int customerID;
        string productID;
        string productName;
        char size;
        double unitPrice;
        int quantity;
        int returnedQty;
        string date;
        
        
    public:
        // constructors
        Order();
        Order(int orderID, int customerID, string productID, string productName, double unitPrice, int quantity, char size, string date);  //for purchases
        
        // getters
        int getOrderID() const;
        int getCustomerID() const;
        string getProductID() const;
        string getProductName() const;
        char getSize() const;
        double getUnitPrice() const;
        int getQuantity() const;
        int getReturnedQty() const;
        string getDate() const;

        //setters
        void setReturnedQty(int returnedQty);

        //class methods
        int getRemainingQuantity() const;

};

string getTodayDate();

#endif