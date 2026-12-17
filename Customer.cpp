#include "Customer.h"

Customer::Customer(){
    customerID=0;
    username="";
    password="";
}

Customer::Customer(int id, string user, string pass){
    customerID=id;
    username=user;
    password=pass;
}

int Customer::getCustomerID(){
    return customerID;
}

string Customer::getUsername(){
    return username;
}

string Customer::getPassword(){
    return password;
}

void Customer::displayCustomer(){
    cout<<"ID: "<<customerID<<endl<<"Username: "<<username<<endl;
}