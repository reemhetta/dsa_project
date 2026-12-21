//
// Created by salma on 12/15/2026.
//

#include "admin.h"
#include "Input.h"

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
    getline(cin >> ws, name);

    cout << "Enter price: ";
    if (!readDouble(price))
    {
        cout << "Invalid price. Product not added.\n";
        return;
    }

    cout << "Enter stock quantity: ";
    if (!readInt(stock))
    {
        cout << "Invalid stock. Product not added.\n";
        return;
    }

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
    if (!readInt(choice))
    {
        cout << "Invalid choice.\n";
        return;
    }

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
        if (!readDouble(newPrice))
        {
            cout << "Invalid price.\n";
            return;
        }
        products.updatePrice(id, newPrice);
    }
    else if (choice == 3)
    {
        int newStock;
        cout << "Enter new stock: ";
        if (!readInt(newStock))
        {
            cout << "Invalid stock.\n";
            return;
        }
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

void admin::lowStockReport(ProductList& products) const
{
    int threshold;
    cout << "Enter the stock limit (products below this will be shown): ";
    if (!readInt(threshold) || threshold < 0)
    {
        cout << "Invalid limit.\n";
        return;
    }

    cout << "\n--- Low Stock Report (below " << threshold << ") ---\n";
    products.displayLowStock(threshold);
}

void admin::customerOrderReport(OrderList& orders, CustomerList& customers) const
{
    int customerID;
    cout << "Enter the customer ID: ";
    if (!readInt(customerID))
    {
        cout << "Invalid customer ID.\n";
        return;
    }

    Customer* c = customers.searchCustomerByID(customerID);
    if (c == 0)
    {
        cout << "No customer found with ID " << customerID << ".\n";
        return;
    }

    int count = orders.countByCustomer(customerID);
    cout << "Customer " << customerID << " (" << c->getUsername() << ") has made "
         << count << " orders.\n";
}