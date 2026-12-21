
#ifndef CUSTOMERLIST_H
#define CUSTOMERLIST_H

#include "Customer.h"

class CustomerList
{
private:

    struct Node
    {
        Customer data;
        Node* next;
    };

    Node* head;
    int nextCustomerID;

    Customer* currentCustomer;
    friend class FileManager;

public:

    CustomerList();

    //customer operations
    void registerCustomer(string username, string password);
    bool loginCustomer(string username, string password);
    void logoutCustomer();


    //searching
    Customer* searchCustomerByID(int id);

    //displaying
    void displayCustomers();

    //get the currently logged in customers
    Customer* getCurrentCustomer();

    //destructor
    ~CustomerList();

};

#endif
