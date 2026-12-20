#include "Customer.h"

Customer::Customer() : user(), customerID(0){}

Customer::Customer(int id, string uname, string pass) : user(uname, pass){
    customerID = id;
}

int Customer::getCustomerID() const{
    return customerID;
}


void Customer::display() const
{
    cout << "ID: " << customerID << "  Username: " << username << endl;
}