//
// Created by salma on 12/15/2026.
//

#include "admin.h"
admin:: admin() : user(), adminID(0){}
admin:: admin(int id, string name, string pass) : user(name,pass), adminID(id){}

int admin::getadminID() const {
    return adminID;
}
void admin:: display() const {
    cout<<"Admin ID: "<<adminID<<endl;
    user:: display();
}

void admin::displayAllProducts(ProductList& products) const
{
    cout << "\n--- All Products ---\n";
    products.displayAllProducts();
}

void admin::addProduct(ProductList& products) const
{
    products.addProduct();
}

void admin::adjustProduct(ProductList& products) const
{
    products.updateProduct();
}

void admin::deleteProduct(ProductList& products) const
{
    string id;
    cout << "Enter the ID of the product to delete: ";
    cin >> id;

    if (products.deleteProduct(id))
        cout << "Product " << id << " was deleted.\n";
    else
        cout << "No product found with ID " << id << ".\n";
}