#include <iostream>
#include <ctime>
#include <string>
#include "Order.h"


Order :: Order(){
    orderID = 0;
    customerID = 0;
    productID = "";
    productName = "";
    quantity = 0;
    size = '-';
    date = "";
    unitPrice = 0.0;
    returnedQty = 0;

}


Order :: Order(int orderID, int customerID, string productID, string productName, double unitPrice, int quantity, char size,  string date)
{
    this-> orderID = orderID;
    this-> customerID = customerID;
    this-> productID = productID;
    this-> productName = productName;
    this-> quantity = quantity;
    this-> size = size;
    this-> date = date;
    this-> unitPrice = unitPrice;
    returnedQty = 0;   
}


int Order::getOrderID() const { return orderID; }
int Order::getCustomerID() const { return customerID;}
string Order::getProductID() const { return productID;}
string Order::getProductName() const { return productName;}
char Order::getSize() const { return size; }
double Order::getUnitPrice() const {return unitPrice;}
int Order::getQuantity() const { return quantity;}
int Order::getReturnedQty() const { return returnedQty;}
string Order::getDate() const { return date;}

void Order::setReturnedQty(int returnedQty) {this -> returnedQty = returnedQty; }

int Order ::getRemainingQuantity()const{return quantity - returnedQty;}

string getTodayDate()
{
    time_t now = time(0);
    tm* currentDate = localtime(&now);
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", currentDate);
    return string(buffer);
}

