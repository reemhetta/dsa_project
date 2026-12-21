//
// Created by salma on 12/21/2026.
//

#include "FileManager.h"


const string FileManager:: PRODUCTS_FILE = "products.txt";
const string FileManager::CUSTOMERS_FILE = "customers.txt";
const string FileManager::ADMINS_FILE    = "admins.txt";
const string FileManager::ORDERS_FILE    = "orders.txt";


// SAVING

// products.txt
// nextId
// id|name|price|stock|sizes
void FileManager::saveProducts(const ProductList &products) {
    // like cout but the text goes to a file instead, out is variable name
    ofstream out(PRODUCTS_FILE.c_str());
    if (!out)
    {
        cout << "Warning: could not write " << PRODUCTS_FILE << endl;
        return;
    }

    out << products.nextId << endl;

    out << fixed << setprecision(2);
    ProductList::Node* cur = products.head;
    while (cur != 0)
    {
        const Product& p = cur->data;
        out << p.getId()    << DELIMITER
            << p.getName()  << DELIMITER
            << p.getPrice() << DELIMITER
            << p.getStock() << DELIMITER
            << p.getSizes() << endl;
        cur = cur->next;
    }
}

// admins.txt
// line 1: nextadminID
// then:   id|username|password
void FileManager::saveAdmins(const AdminList& admins)
{
    ofstream out(ADMINS_FILE.c_str());
    if (!out)
    {
        cout << "Warning: could not write " << ADMINS_FILE << endl;
        return;
    }

    out << admins.nextadminID << endl;

    AdminList::Node* cur = admins.head;
    while (cur != 0)
    {
        const admin& a = cur->data;
        out << a.getadminID()  << DELIMITER
            << a.getUsername() << DELIMITER
            << a.getPassword() << endl;
        cur = cur->next;
    }
}

// customers.txt
// line 1: nextCustomerID
// then:   id|username|password
void FileManager::saveCustomers(const CustomerList& customers)
{
    ofstream out(CUSTOMERS_FILE.c_str());
    if (!out)
    {
        cout << "Warning: could not write " << CUSTOMERS_FILE << endl;
        return;
    }

    out << customers.nextCustomerID << endl;

    CustomerList::Node* cur = customers.head;
    while (cur != 0)
    {
        const Customer& c = cur->data;
        out << c.getCustomerID() << DELIMITER
            << c.getUsername()   << DELIMITER
            << c.getPassword()   << endl;
        cur = cur->next;
    }
}


// orders.txt
// line 1: nextID
// then:   orderID|customerID|productID|productName|unitPrice|quantity|size|returnedQty|date
void FileManager::saveOrders(const OrderList& orders)
{
    ofstream out(ORDERS_FILE.c_str());
    if (!out)
    {
        cout << "Warning: could not write " << ORDERS_FILE << endl;
        return;
    }

    out << orders.nextID << endl;

    out << fixed << setprecision(2);
    OrderList::OrderNode* cur = orders.head;
    while (cur != 0)
    {
        const Order& o = cur->order;
        out << o.getOrderID()     << DELIMITER
            << o.getCustomerID()  << DELIMITER
            << o.getProductID()   << DELIMITER
            << o.getProductName() << DELIMITER
            << o.getUnitPrice()   << DELIMITER
            << o.getQuantity()    << DELIMITER
            << o.getSize()        << DELIMITER
            << o.getReturnedQty() << DELIMITER
            << o.getDate()        << endl;
        cur = cur->next;
    }
}


// writes all four files
void FileManager::saveAll(const ProductList& products,
                          const CustomerList& customers,
                          const AdminList& admins,
                          const OrderList& orders)
{
    saveProducts(products);
    saveCustomers(customers);
    saveAdmins(admins);
    saveOrders(orders);
}


// LOADING


// helpers that only this file can see
namespace
{
    // true if s is only digits and not very long number
    bool isInteger(const string& s)
    {
        if (s.length() == 0 || s.length() > 9) return false;
        for (int i = 0; i < s.length(); i++)
            if (s[i] < '0' || s[i] > '9') return false;
        return true;
    }
    // true if s looks like 12 or 12.50 (digits with at most one dot)
    bool isDecimal(const string& s)
    {
        if (s.length() == 0) return false;
        int dots = 0;
        int digits = 0;
        for (int i = 0; i < s.length(); i++)
        {
            if (s[i] == '.') dots++;
            else if (s[i] >= '0' && s[i] <= '9') digits++;
            else return false;
        }
        return dots <= 1 && digits > 0;
    }
}

// cuts a line at every '|' and stores the pieces in fields[]
// returns how many pieces the line had, even if more than maxFields to detect corrupted lines
int FileManager::splitLine(const string& line, string fields[], int maxFields)
{
    int count = 0;
    string current = "";

    for (int i = 0; i < line.length(); i++)
    {
        if (line[i] == DELIMITER)
        {
            if (count < maxFields) fields[count] = current;
            count++;
            current = "";
        }
        else
        {
            current += line[i];
        }
    }

    // the last piece has no '|' after it
    if (count < maxFields) fields[count] = current;
    count++;

    return count;
}

//appending helpers

// adds a customer with an id at the end of the list for registration
void FileManager::appendCustomer(CustomerList& customers, int id,
                                 const string& username, const string& password)
{
    CustomerList::Node* added = new CustomerList::Node();
    added->data = Customer(id, username, password);
    added->next = 0;

    if (customers.head == 0)
    {
        customers.head = added;
    }
    else
    {
        CustomerList::Node* cur = customers.head;
        while (cur->next != 0)
            cur = cur->next;
        cur->next = added;
    }
}

// same idea for admins
void FileManager::appendAdmin(AdminList& admins, int id,
                              const string& username, const string& password) {
    AdminList::Node* added = new AdminList::Node(admin(id, username, password));

    if (admins.head == 0)
    {
        admins.head = added;
    }
    else
    {
        AdminList::Node* cur = admins.head;
        while (cur->next != 0)
            cur = cur->next;
        cur->next = added;
    }
}


//important
//atoi(text) converts text to an int. atoi("42") gives 42.
//atof(text) converts text to a double. atof("34.50") gives 34.5.


// products.txt  ->  ProductList
bool FileManager::loadProducts(ProductList &products) {
    ifstream in(PRODUCTS_FILE.c_str());
    if (!in) return false; // file doesn't exist

    string counterLine;
    if (!getline(in, counterLine)) return true; // file exists but is empty

    string f[MAX_FIELDS];
    string line;
    int skipped = 0;

    while (getline(in, line)) {
        if (splitLine(line, f, MAX_FIELDS) != 5) { skipped++; continue; } // wrong field count
        if (f[0] == "" || f[1] == "" || f[4] == "") { skipped++; continue; } // missing text
        if (!isDecimal(f[2]) || !isInteger(f[3])) { skipped++; continue; }   // bad numbers

        double price = atof(f[2].c_str());
        int stock = atoi(f[3].c_str());

        if (price <= 0) { skipped++; continue; }                        // price must be > 0
        if (!products.sizesAreValid(f[4])) { skipped++; continue; }     // "-" or up to 3 of S, M, L
        if (products.searchProduct(f[0]) != 0) { skipped++; continue; } // duplicate product ID

        products.addProduct(Product(f[0], f[1], price, stock, f[4]));
    }

    if (isInteger(counterLine))
        products.nextId = atoi(counterLine.c_str());

    if (skipped > 0)
        cout << "Warning: skipped " << skipped << " invalid line(s) in "
             << PRODUCTS_FILE << endl;

    return true;
}


// customers.txt  ->  CustomerList
bool FileManager::loadCustomers(CustomerList &customers) {
    ifstream in(CUSTOMERS_FILE.c_str());
    if (!in) return false;

    string counterLine;
    if (!getline(in, counterLine)) return true;

    string f[MAX_FIELDS];
    string line;
    while (getline(in, line)) {
        if (splitLine(line, f, MAX_FIELDS) != 3) continue;
        if (!isInteger(f[0]) || f[1] == "" || f[2] == "") continue;

        appendCustomer(customers, atoi(f[0].c_str()), f[1], f[2]);
    }

    if (isInteger(counterLine))
        customers.nextCustomerID = atoi(counterLine.c_str());
    return true;
}


// admins.txt  ->  AdminList
bool FileManager::loadAdmins(AdminList& admins)
{
    ifstream in(ADMINS_FILE.c_str());
    if (!in) return false;

    string counterLine;
    if (!getline(in, counterLine)) return true;

    string f[MAX_FIELDS];
    string line;
    while (getline(in, line))
    {
        if (splitLine(line, f, MAX_FIELDS) != 3) continue;
        if (!isInteger(f[0]) || f[1] == "" || f[2] == "") continue;

        appendAdmin(admins, atoi(f[0].c_str()), f[1], f[2]);
    }

    if (isInteger(counterLine))
        admins.nextadminID = atoi(counterLine.c_str());
    return true;
}


// orders.txt  ->  OrderList
bool FileManager::loadOrders(OrderList& orders)
{
    ifstream in(ORDERS_FILE.c_str());
    if (!in) return false;

    string counterLine;
    if (!getline(in, counterLine)) return true;

    string f[MAX_FIELDS];
    string line;
    while (getline(in, line))
    {
        if (splitLine(line, f, MAX_FIELDS) != 9) continue;

        if (!isInteger(f[0]) || !isInteger(f[1])) continue;   // orderID, customerID
        if (f[2] == "" || f[3] == "") continue;               // productID, name
        if (!isDecimal(f[4])) continue;                       // unit price
        if (!isInteger(f[5]) || !isInteger(f[7])) continue;   // quantity, returned
        if (f[6].length() != 1) continue;                     // size is ONE character
        if (f[8] == "") continue;                             // date

        int quantity = atoi(f[5].c_str());
        int returned = atoi(f[7].c_str());
        if (quantity < 1 || returned > quantity) continue;    // returns can't exceed purchase

        Order o(atoi(f[0].c_str()), atoi(f[1].c_str()), f[2], f[3],
                atof(f[4].c_str()), quantity, f[6][0], f[8]);
        o.setReturnedQty(returned);
        orders.insert(o);
    }

    if (isInteger(counterLine))
        orders.nextID = atoi(counterLine.c_str());
    return true;
}

// tries all four files.
bool FileManager::loadAll(ProductList& products,
                          CustomerList& customers,
                          AdminList& admins,
                          OrderList& orders)
{
    bool p = loadProducts(products);
    bool c = loadCustomers(customers);
    bool a = loadAdmins(admins);
    bool o = loadOrders(orders);

    return p || c || a || o;
}

//SEEDING
// Fills the empty lists with starter data (first run only).
// Does NOT save: the caller does that right after.
void FileManager::seedDefaults(ProductList& products,
                               CustomerList& customers,
                               AdminList& admins,
                               OrderList& orders)
{
    // ---- 12 products (stock already adjusted for the seed orders below) ----
    products.addProduct(Product("P3001", "Espresso",      13, 11, "SM"));
    products.addProduct(Product("P3002", "Americano",     16, 19, "SML"));
    products.addProduct(Product("P3003", "Latte",         19, 24, "SML"));
    products.addProduct(Product("P3004", "Cappuccino",    22,  7, "SML"));
    products.addProduct(Product("P3005", "Mocha",         25, 14, "SML"));
    products.addProduct(Product("P3006", "Iced coffee",   28, 23, "SML"));
    products.addProduct(Product("P3007", "Tea",           31,  6, "SML"));
    products.addProduct(Product("P3008", "Hot chocolate", 34, 13, "SML"));
    products.addProduct(Product("P3009", "Croissant",     37, 19, "-"));
    products.addProduct(Product("P3010", "Muffin",        40, 27, "-"));
    products.addProduct(Product("P3011", "Cookie",        43,  8, "-"));
    products.addProduct(Product("P3012", "Bottled water", 46, 17, "-"));
    products.nextId = 3013;

    // ---- 3 test customers ----
    appendCustomer(customers, 1, "customer1", "pass1");
    appendCustomer(customers, 2, "customer2", "pass2");
    appendCustomer(customers, 3, "customer3", "pass3");
    customers.nextCustomerID = 4;

    // ---- 1 admin ----
    appendAdmin(admins, 1, "admin", "admin123");
    admins.nextadminID = 2;

    // ---- 6 orders ----
    // Order(orderID, customerID, productID, productName, unitPrice, quantity, size, date)
    orders.insert(Order(1000, 1, "P3003", "Latte",      34, 2, 'M', "2026-12-01"));
    orders.insert(Order(1001, 1, "P3009", "Croissant",  37, 1, '-', "2026-12-01"));

    Order returned(1002, 2, "P3004", "Cappuccino", 52, 3, 'L', "2026-12-05");
    returned.setReturnedQty(1);                 // 1 of the 3 was returned
    orders.insert(returned);

    orders.insert(Order(1003, 2, "P3001", "Espresso",   13, 1, 'S', "2026-12-05"));
    orders.insert(Order(1004, 3, "P3005", "Mocha",      25, 2, 'S', "2026-12-10"));
    orders.insert(Order(1005, 3, "P3011", "Cookie",     43, 2, '-', "2026-12-10"));
    orders.nextID = 1006;
}