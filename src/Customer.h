
#ifndef CUSTOMER_H
#define CUSTOMER_H
#include <iostream>
#include <string>
#include "user.h"
using namespace std;

class Customer: public user
{
private:
    int customerID;

public:
    Customer();
    Customer(int id, string uname, string pass);

    int getCustomerID() const;
    
    void display() const;
};

#endif
