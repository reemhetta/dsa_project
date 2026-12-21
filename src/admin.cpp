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
    string name, sizes;
    double price;
    int stock;

    cout << "Enter product name: ";
    getline(cin >> ws, name); //ws skips any leftover newline

    cout << "Enter price: ";
    cin >> price;

    cout << "Enter stock quantity: ";
    cin >> stock;

    cout << "Enter sizes (- for none, or up to 3 letters from S, M, L e.g. SML): ";
    cin >> sizes;

    products.addProduct(name, price, stock, sizes);
}


void admin::adjustProduct(ProductList& products) const
{
    string id;
    cout << "Enter the ID of the product to adjust: ";
    cin >> id;

    Product* p = products.searchProduct(id);
    if (p == 0)
    {
        cout << "No product found with ID " << id << ".\n";
        return;
    }

    cout << "\nCurrent details:\n";
    p->display();

    cout << "\nWhat would you like to change?\n";
    cout << "1. Name\n";
    cout << "2. Price\n";
    cout << "3. Stock\n";
    cout << "4. Sizes\n";
    cout << "Choice: ";

    int choice;
    cin >> choice;

    if (choice == 1)
    {
        string newName;
        cout << "Enter new name: ";
        getline(cin >> ws, newName);
        products.updateName(id, newName);
    }
    else if (choice == 2)
    {
        double newPrice;
        cout << "Enter new price: ";
        cin >> newPrice;
        products.updatePrice(id, newPrice);
    }
    else if (choice == 3)
    {
        int newStock;
        cout << "Enter new stock: ";
        cin >> newStock;
        products.updateStock(id, newStock);
    }
    else if (choice == 4)
    {
        string newSizes;
        cout << "Enter new sizes (- for none, or up to 3 letters from S, M, L): ";
        cin >> newSizes;
        products.updateSizes(id, newSizes);
    }
    else
    {
        cout << "Invalid choice.\n";
    }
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