#include "ProductList.h"
#include <iostream>
#include <iomanip>
#include <cctype>


// Checks the sizes 
bool ProductList::sizesAreValid(const string& sizes) const{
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


string ProductList::makeId(){

    string id = "P" + to_string(nextId);
    while (searchProduct(id) != 0)     
    {
        nextId++;                            
        id = "P" + to_string(nextId);
    }
    nextId++;                            
    return id;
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



Product* ProductList::searchProduct(const string& id){

    Node* current = head;                  

    while (current != 0){

        if (current->data.getId() == id){  
            return &current->data;  
        }  

        current = current->next;           
    }

    return 0;                            
}




//adds an already created product object to the linked list
void ProductList::addProduct(const Product &other){

    Node* newNode = new Node(other);

    if (head == 0){        
        head = newNode;
    }

    else {
        Node* current = head;

        while (current->next != 0){           
            current = current->next;
        }  

        current->next = newNode;                     
    }
}




// add new product
void ProductList::addProduct(const string& name, double price, int stock, const string& sizes){

    if (name == ""){
        cout << "Product not added: the name cannot be empty \n";
        return;
    }
    if (price <= 0){
        cout << "Product not added: the price must be greater than 0 \n";
        return;
    }
    if (stock < 0){
        cout << "Product not added: the stock cannot be negative \n";
        return;
    }
    if (!sizesAreValid(sizes)){
        cout << "Product not added: sizes must be - or up to 3 letters from S, M, L (example: SML) \n";
        return;
    }

    string id = makeId();
    addProduct(Product(id, name, price, stock, sizes));
    cout << "Product added successfully with ID " << id << " \n";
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

      while (temp != nullptr){

        if (temp->data.getStock() > 0){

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
void ProductList::deleteProduct(const string& id){
    // empty list
    if (head == nullptr){ 
        cout << "Product not deleted: there are no products \n";
        return;  
    }

    // the product is the first node
    if (head->data.getId() == id){
        
        Node* temp = head;                        
        head = head->next;
        delete temp;
        cout << "Product " << id << " was deleted successfully \n";
        return;
    }


    Node* cur = head;
    while (cur->next != nullptr){

        if (cur->next->data.getId() == id){

            Node* temp = cur->next;            
            cur->next = temp->next;             
            delete temp;

            cout << "Product " << id << " was deleted successfully \n";
            return;
        }
        cur = cur->next;                      
    }
    cout << "Product not deleted: no product found with ID " << id << " \n";
}




void ProductList::updateName(const string& id, const string& newName){
    Product* p = searchProduct(id);
    if (p == 0){

        cout << "Name not updated: no product found with ID " << id << "\n";
        return;
    }                   
    if (newName == ""){
        cout << "Name not updated: the name cannot be empty \n";
        return;
    }               
    p->setName(newName);
    cout << "Name of product " << id << " was updated successfully \n";
}


void ProductList::updatePrice(const string& id, double newPrice){
    Product* p = searchProduct(id);
    if (p == 0){ 
        cout << "Price not updated: no product found with ID " << id << " \n";
        return;
    }

    if (newPrice <= 0){
        cout << "Price not updated: the price must be greater than 0 \n";
        return;
    }

    p->setPrice(newPrice);
    cout << "Price of product " << id << " was updated successfully \n";
}



void ProductList::updateStock(const string& id, int newStock){
    Product* p = searchProduct(id);
    if (p == 0){
        cout << "Stock not updated: no product found with ID " << id << " \n";
        return;
    }
    if (newStock < 0){
        cout << "Stock not updated: the stock cannot be negative \n";
        return;
    }
    p->setStock(newStock);
    cout << "Stock of product " << id << " was updated successfully \n";
}




void ProductList::updateSizes(const string& id, const string& newSizes){

    Product* p = searchProduct(id);
    if (p == 0){
        cout << "Sizes not updated: no product found with ID " << id << " \n";
        return;
    }
    if (!sizesAreValid(newSizes)){
        cout << "Sizes not updated: sizes must be - or up to 3 letters from S, M, L (example: SML) \n";
        return;
    }
    p->setSizes(newSizes);
    cout << "Sizes of product " << id << " were updated successfully \n";
}
