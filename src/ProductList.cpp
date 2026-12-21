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

    string upperId = id;
    for (int i = 0; i < upperId.length(); i++)
        upperId[i] = toupper(upperId[i]);
    
    Node* current = head;                  

    while (current != 0){

        if (current->data.getId() == upperId){  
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
    if (name.find('|') != string::npos){
        cout << "Product not added: the name cannot contain '|' \n";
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


// Delete a product by ID. Returns true if it was found and deleted.
bool ProductList::deleteProduct(const string& id){
    if (head == nullptr){
        return false;
    }

    string upperId = id;
    for (int i = 0; i < upperId.length(); i++)
        upperId[i] = toupper(upperId[i]);

    // the product is the first node
    if (head->data.getId() == upperId){
        Node* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    Node* cur = head;
    while (cur->next != nullptr){
        if (cur->next->data.getId() == upperId){
            Node* temp = cur->next;
            cur->next = temp->next;
            delete temp;
            return true;
        }
        cur = cur->next;
    }
    return false;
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
    if (newName.find('|') != string::npos){
        cout << "Name not updated: the name cannot contain '|' \n";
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


void ProductList::displayLowStock(int threshold) const {
    bool found = false; // true when first product is found
    Node *temp = head;

    while (temp!= 0) {
        if (temp->data.getStock() < threshold) {
            if (!found) {
                cout << left << setw(10) << "ID";
                cout << left << setw(22) << "Name";
                cout << left << setw(12) << "Price";
                cout << left << setw(10) << "Stock";
                cout << "Sizes\n";
                cout << "---------------------------------------------------------------\n";
                found= true;
            }

            temp->data.display();
        }
        temp = temp->next;
    }

    if (!found) {
        cout << "No products have stock below "<< threshold << endl;
    }
}
