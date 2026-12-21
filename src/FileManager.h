//
// Created by salma on 12/21/2026.
//

#ifndef DSA_PROJECT_FILEMANAGER_H
#define DSA_PROJECT_FILEMANAGER_H

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <iomanip>
#include "ProductList.h"
#include "CustomerList.h"
#include "AdminList.h"
#include "OrderList.h"
using namespace std;

class FileManager
{
private:
    // ---- the four data files (defined in FileManager.cpp) ----
    static const string PRODUCTS_FILE;
    static const string CUSTOMERS_FILE;
    static const string ADMINS_FILE;
    static const string ORDERS_FILE;

    static const char DELIMITER = '|';
    static const int MAX_FIELDS = 10;


    static int splitLine(const string& line, string fields[], int maxFields);

    // save function for every file
    static void saveProducts(const ProductList& products);
    static void saveCustomers(const CustomerList& customers);
    static void saveAdmins(const AdminList& admins);
    static void saveOrders(const OrderList& orders);

    // load function for every file
    // each returns false if the file could not be opened
    static bool loadProducts(ProductList& products);
    static bool loadCustomers(CustomerList& customers);
    static bool loadAdmins(AdminList& admins);
    static bool loadOrders(OrderList& orders);

    // ---- append helpers (used by loading AND seeding) ----
    // They add a record with a GIVEN id, skipping validation and messages.
    static void appendCustomer(CustomerList& customers, int id,
                               const string& username, const string& password);
    static void appendAdmin(AdminList& admins, int id,
                            const string& username, const string& password);

public:
    // Writes all four files.
    static void saveAll(const ProductList& products,
                        const CustomerList& customers,
                        const AdminList& admins,
                        const OrderList& orders);

    // Reads the files into the (empty) lists.
    // Returns false if NO file exists, which means first run.
    static bool loadAll(ProductList& products,
                        CustomerList& customers,
                        AdminList& admins,
                        OrderList& orders);

    // Fills the (empty) lists with the starter data.
    static void seedDefaults(ProductList& products,
                             CustomerList& customers,
                             AdminList& admins,
                             OrderList& orders);
};


#endif //DSA_PROJECT_FILEMANAGER_H
