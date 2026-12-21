#include <iostream>
#include <string>
#include "FileManager.h"
#include "Input.h"
using namespace std;


void customerMenu(ProductList& products, CustomerList& customers, AdminList& admins, OrderList& orders)
{
    int id = customers.getCurrentCustomer()->getCustomerID();
    int choice;

    while (true)
    {
        cout << "\n--- Customer Menu ---\n";
        cout << "1. Display products\n";
        cout << "2. Buy a product\n";
        cout << "3. Return a product\n";
        cout << "4. Today's receipt\n";
        cout << "5. All orders receipt\n";
        cout << "6. Log out\n";
        cout << "Choice: ";

        if (!readInt(choice))
        {
            cout << "Invalid input.\n";
            continue;
        }

        if (choice == 1)
        {
            products.displayAvailableProducts();
        }
        else if (choice == 2)
        {
            if (orders.purchase(products, id))
                FileManager::saveAll(products, customers, admins, orders);
        }
        else if (choice == 3)
        {
            if (orders.returnOrder(products, id))
                FileManager::saveAll(products, customers, admins, orders);
        }
        else if (choice == 4)
        {
            orders.displayReceipt(id, true);
        }
        else if (choice == 5)
        {
            orders.displayReceipt(id, false);
        }
        else if (choice == 6)
        {
            customers.logoutCustomer();
            return;
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }
}


void adminMenu(ProductList& products, CustomerList& customers, AdminList& admins, OrderList& orders)
{
    admin* a = admins.getCurrentadmin();
    int choice;

    while (true)
    {
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Display all products\n";
        cout << "2. Adjust a product\n";
        cout << "3. Delete a product\n";
        cout << "4. Add a product\n";
        cout << "5. Low-stock report\n";
        cout << "6. Customer order report\n";
        cout << "7. Log out\n";
        cout << "Choice: ";

        if (!readInt(choice))
        {
            cout << "Invalid input.\n";
            continue;
        }

        if (choice == 1)
        {
            a->displayAllProducts(products);
        }
        else if (choice == 2)
        {
            a->adjustProduct(products);
            FileManager::saveAll(products, customers, admins, orders);
        }
        else if (choice == 3)
        {
            a->deleteProduct(products);
            FileManager::saveAll(products, customers, admins, orders);
        }
        else if (choice == 4)
        {
            a->addProduct(products);
            FileManager::saveAll(products, customers, admins, orders);
        }
        else if (choice == 5)
        {
            a->lowStockReport(products);
        }
        else if (choice == 6)
        {
            a->customerOrderReport(orders, customers);
        }
        else if (choice == 7)
        {
            admins.logoutadmin();
            return;
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }
}


int main()
{
    ProductList products;
    CustomerList customers;
    AdminList admins;
    OrderList orders;

    // load saved data, or use the starter data on the first run
    if (!FileManager::loadAll(products, customers, admins, orders))
    {
        cout << "No saved data found. Loading starter data.\n";
        FileManager::seedDefaults(products, customers, admins, orders);
        FileManager::saveAll(products, customers, admins, orders);
    }

    int choice;
    string username, password;

    while (true)
    {
        cout << "\n===== Coffee Shop =====\n";
        cout << "1. Customer sign in\n";
        cout << "2. Register\n";
        cout << "3. Admin sign in\n";
        cout << "0. Exit\n";
        cout << "Choice: ";

        if (!readInt(choice))
        {
            cout << "Invalid input.\n";
            continue;
        }

        if (choice == 1)
        {
            cout << "Username: ";
            cin >> username;
            cout << "Password: ";
            cin >> password;

            if (customers.loginCustomer(username, password))
                customerMenu(products, customers, admins, orders);
        }
        else if (choice == 2)
        {
            cout << "Choose a username: ";
            cin >> username;
            cout << "Choose a password: ";
            cin >> password;

            customers.registerCustomer(username, password);
            FileManager::saveAll(products, customers, admins, orders);
        }
        else if (choice == 3)
        {
            cout << "Admin username: ";
            cin >> username;
            cout << "Password: ";
            cin >> password;

            if (admins.loginadmin(username, password))
                adminMenu(products, customers, admins, orders);
        }
        else if (choice == 0)
        {
            FileManager::saveAll(products, customers, admins, orders);
            cout << "Data saved. Goodbye.\n";
            break;
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
