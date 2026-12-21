#include "CustomerList.h"

CustomerList::CustomerList(){
    head=NULL;
    nextCustomerID=1;
    currentCustomer=NULL;
}

void CustomerList::registerCustomer(string username, string password){
    //username valid??
    if(username=="" || username.find(' ') != string::npos || username.find('|') != string::npos){
        cout<<"Invalid username!!! cannot be empty or contain spaces or '|'."<<endl;
        return;
    }

    //password valid??
    if(password.length() < 4 || password.find(' ') != string::npos || password.find('|') != string::npos){
        cout<<"Invalid password!!! Use at least 4 characters, no spaces and no '|'." <<endl;
        return;
    }

    //username repeated??
    Node* temp =head;
    while(temp != NULL){
        if (temp->data.getUsername() == username){
            cout<<"Username already exists!" <<endl;
            return;
        }
        temp=temp->next;
    }

    Node* newNode =new Node();
    newNode->data = Customer(nextCustomerID, username, password);
    newNode->next =NULL;

    if (head == NULL){
        head = newNode;
    }
    else {
        temp=head;
        while (temp->next != NULL)
            temp=temp->next;

        temp->next = newNode;
    }

    cout<<"Registration successful. Your ID is "<<nextCustomerID<<endl;
    nextCustomerID++;

} 

//signing in
bool CustomerList::loginCustomer(string username, string password)
{
    if (currentCustomer != NULL)
    {
        cout << "A customer is already logged in. Log out first." << endl;
        return false;
    }

    Node* temp = head;
    while (temp != NULL)
    {
                if (temp->data.checkLogin(username, password))
        {
            currentCustomer = &temp->data;
            cout << "Login successful!" << endl;
            return true;
        }
        temp = temp->next;
    }

    cout << "Wrong username or password!" << endl;
    return false;
}

//signing out
void CustomerList::logoutCustomer()
{
    if (currentCustomer == NULL)
    {
        cout << "No customer is logged in." << endl;
        return;
    }

    currentCustomer = NULL;
    cout << "Logged out successfully." << endl;
}

//search using the customer ID
Customer* CustomerList::searchCustomerByID(int id)
{
    Node* temp = head;
    while (temp != NULL)
    {
        if (temp->data.getCustomerID() == id)
            return &temp->data;
        temp = temp->next;
    }
    return NULL;
}

//display all customers
void CustomerList::displayCustomers()
{
    if (head == NULL)
    {
        cout << "No customers found." << endl;
        return;
    }

    Node* temp = head;
    while (temp != NULL)
    {
        temp->data.display();
        temp = temp->next;
    }
}

Customer* CustomerList::getCurrentCustomer()
{
    return currentCustomer;
}

CustomerList::~CustomerList()
{
    while (head != NULL)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}