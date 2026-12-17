
#ifndef CUSTOMER_H
#define CUSTOMER_H
#include <iostream>
#include <string>
using namespace std;

class Customer
{
private:
    int customerID;
    string username;
    string password;

public:
    Customer();
    Customer(int id, string user, string pass);

    int getCustomerID();
    string getUsername();
    string getPassword();

    void displayCustomer();
};

#endif
