#include "ProductList.h"
#include <iostream>
#include <iomanip>
#include <cctype>


// Checks the sizes 
static bool sizesAreValid(const string& sizes)
{
    if (sizes == "-"){
         return true;
    }     
         
    if (sizes.length() == 0 || sizes.length() > 3){
         return false;
    }

    for (int i = 0; i < sizes.length(); i++){

        char c = toupper(sizes[i]);
        if (c != 'S' && c != 'M' && c != 'L'){
             return false;
        }     
    }
    return true;
}


ProductList::ProductList() : head(0), nextId(3001) {}

ProductList::~ProductList(){
    while (head != 0)
    {
        Node* temp = head;      
        head = head->next;      
        delete temp;
    }
}



Product* ProductList::searchProduct(const string& id)
{
    Node* current = head;                  

    while (current != 0)                   
    {
        if (current->data.getId() == id){  
            return &current->data;  
        }  

        current = current->next;           
    }

    return 0;                            
}



void ProductList::addProduct(const Product &other)
{
    Node* newNode = new Node(other);

    if (head == 0){        
        head = newNode;
    }

    else {

        Node* current = head;
        while (current->next != 0)           
            current = current->next;
        current->next = newNode;                     
    }
}



string ProductList::makeId()
{
    string id = "P" + to_string(nextId);
    while (searchProduct(id) != 0)     
    {
        nextId++;                            
        id = "P" + to_string(nextId);
    }
    nextId++;                            
    return id;
}




// add new product
string ProductList::addProduct(const string& name, double price, int stock, const string& sizes){

    if (name == ""){
        cout << "Error: the name cannot be empty\n";
        return "";
    }
    if (price <= 0){
        cout << "Error: the price must be greater than 0\n";
        return "";
    }
    if (stock < 0){
        cout << "Error: the stock cannot be negative\n";
        return "";
    }
    if (!sizesAreValid(sizes)){
        cout << "Error: sizes must be - or up to 3 letters from S, M, L (example: SML)\n";
        return "";
    }

    string id = makeId();
    addProduct(Product(id, name, price, stock, sizes));
    return id;
}



// Display all products
void ProductList::displayAllProducts() const{
    
    if (head == 0){
        cout << "There are no products to display \n";
        return;
    }

     cout << left << setw(10) << "ID"
         << setw(22) << "Name"
         << setw(12) << "Price"
         << setw(10) << "Stock"
         << "Sizes\n";

    cout << "---------------------------------------------------------------\n";


    Node* temp = head;
    while (temp!= 0){
        temp -> data.display();
        temp= temp -> next;
    }
}



//Display Available Products
void ProductList::displayAvailableProducts() const{
    Node *temp = head;
    bool found = false;

    cout << left << setw(10) << "ID"
         << setw(22) << "Name"
         << setw(12) << "Price"
         << setw(10) << "Stock"
         << "Sizes\n";

    cout << "---------------------------------------------------------------\n";

      while (temp != nullptr)
    {
        if (temp->data.getStock() > 0)
        {
            temp->data.display();
            found = true;
        }

        temp = temp->next;
    }

    if (!found){
        cout << "No products are currently available\n";
    }

}


// Delete a product by ID
bool ProductList::deleteProduct(const string& id)
{
    // empty list
    if (head == nullptr){ 
        return false;  
    }

    // the product is the first node
    if (head->data.getId() == id)
    {
        Node* temp = head;                        
        head = head->next;
        delete temp;
        return true;
    }


    Node* cur = head;
    while (cur->next != nullptr)
    {
        if (cur->next->data.getId() == id){
            Node* temp = cur->next;            
            cur->next = temp->next;             
            delete temp;
            return true;
        }
        cur = cur->next;                      
    }
    return false;                               
}


