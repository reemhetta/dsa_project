#include <iostream>
#include <iomanip>   
#include "OrderList.h"
#include "Product.h" 
#include "Sizes.h"
#include "ProductList.h"
#include <limits>


using namespace std;

OrderList::OrderList()
{
    head = NULL;
    nextID = 1000; 
}

OrderList::~OrderList()
{
    OrderNode* current = head;
    OrderNode* temp;

    while (current != NULL)
    {
        temp = current;
        current = current-> next;
        delete temp;
    }
    head = NULL;
}


void OrderList::insert(const Order& o)
{
    OrderNode* order = new OrderNode{o};
   
    if (head == NULL)    // ba3ml insert fe awel position
    {
        head = order;
        return;
    }

    OrderNode* current = head;

    while (current->next != NULL)
    {
        current = current -> next;
    }

    current -> next = order;

}

Order* OrderList::search(int orderID) const
{
    OrderNode* current = head;
    while(current != NULL)
    {
        if (current->order.getOrderID() == orderID)
        {
            return &(current->order);
        }
        
        current = current->next;
    }
    cout << "Order Not Found.\n";
    return NULL;
}

void OrderList::displayAll() const
{
    if (head == nullptr)
    {
        cout << "No orders found." << endl;
        return;
    }

    cout << left
         << setw(8)  << "Order"
         << setw(10) << "Customer"
         << setw(10) << "Product"
         << setw(20) << "Name"
         << setw(6)  << "Size"
         << setw(10) << "Price"
         << setw(6)  << "Qty"
         << setw(10) << "Returned"
         << setw(12) << "Date" << endl;
    cout << string(92, '-') << endl;

    OrderNode* current = head;
    while (current != nullptr)
    {
        const Order& o = current->order;
        cout << left
             << setw(8)  << o.getOrderID()
             << setw(10) << o.getCustomerID()
             << setw(10) << o.getProductID()
             << setw(20) << o.getProductName()
             << setw(6)  << o.getSize()
             << setw(10) << fixed << setprecision(2) << o.getUnitPrice()
             << setw(6)  << o.getQuantity()
             << setw(10) << o.getReturnedQty()
             << setw(12) << o.getDate() << endl;

        current = current->next;
    }
}


void OrderList::displayByCustomer(int customerID) const
{
    bool found = false;
    OrderNode* current = head;

    while (current != nullptr)
    {
        if (current->order.getCustomerID() == customerID)
        {
            const Order& o = current->order;

            if (!found)   // first match: print the header once
            {
                cout << left
                     << setw(8)  << "Order"
                     << setw(10) << "Product"
                     << setw(20) << "Name"
                     << setw(6)  << "Size"
                     << setw(10) << "Price"
                     << setw(6)  << "Qty"
                     << setw(10) << "Returned"
                     << setw(12) << "Date" << endl;
                cout << string(82, '-') << endl;
                found = true;
            }

            cout << left
                 << setw(8)  << o.getOrderID()
                 << setw(10) << o.getProductID()
                 << setw(20) << o.getProductName()
                 << setw(6)  << o.getSize()
                 << setw(10) << fixed << setprecision(2) << o.getUnitPrice()
                 << setw(6)  << o.getQuantity()
                 << setw(10) << o.getReturnedQty()
                 << setw(12) << o.getDate() << endl;
        }
        current = current->next;
    }

    if (!found)
        cout << "No orders found for customer " << customerID << "." << endl;
}


int OrderList::countByCustomer(int customerID) const{

    int counter = 0;
    OrderNode* current = head;
    while(current != NULL)
    {
        if(current->order.getCustomerID() == customerID)
        {
            counter++;
        }
        current = current -> next;
    }

    if (counter == 0)
    {
        cout<< "Customer has no orders.\n";
    
    }

    return counter;
}

int OrderList::getNextID(){return nextID++;}

bool OrderList::purchase(ProductList& products, int customerID)
{
    string productID;
    cout << "Enter the ID of the product you would like to order: ";
    cin  >> productID;
    Product* product = products.searchProduct(productID);
    if (product == NULL)
    {
        cout<< "This product is unavailable.\n";
        return false;
    }

    if (product->getStock() == 0) 
    {
        cout<< "Product has run out.\n";
        return false;
    }

    int quantity;
    do{
    cout<< "Enter quantity: ";
    cin >> quantity;
    readInt();
    if (quantity < 1) cout<< "Invalid quantity.\n";
    else if (product->getStock() < quantity) cout<< "We are sorry there isn't enough stock.\n";
    }while(quantity < 1 || product->getStock() < quantity);

    char size = chooseSize(*product);
    double unitPrice = product->getPrice() + product -> getSizeExtra(size);
    int orderID = getNextID();

    string date = getTodayDate();
    Order order(orderID, customerID, product->getId(), product->getName(), unitPrice, quantity, size, date);

    insert(order);
    int stock = product -> getStock() - quantity;
    product ->setStock(stock);

    cout<<"Your order has been completed successfully.\n";
    return true;
    

}

bool OrderList :: returnOrder(ProductList& products, int customerID)
{
    int orderID;
    cout << "Enter the order ID: ";
    cin >> orderID;
    readInt();

    Order* order = search(orderID);
    if (order == NULL || order -> getCustomerID() != customerID)
    {
        cout<< "Order doesn't exist.\n";
        return false;
    }

    int remainingQty = order->getRemainingQuantity();
    if (remainingQty == 0)
    {
        cout<< "No items left in order to return.\n";
        return false;
    }

    int quantity;
    do{
        cout<< "Enter quantity to return: ";
        cin >> quantity;
        readInt();
        if (quantity < 1 || quantity > remainingQty) cout<< "Invalid quantity.\n";  
    }while(quantity < 1 || quantity > remainingQty);

    Product* product = products.searchProduct(order -> getProductID());
    if (product == NULL)
    {
        cout<< "Product unavailable.\n";
        return false;
    }

    order->setReturnedQty(quantity + order->getReturnedQty());
    product->setStock(product->getStock() + quantity);
    cout<< "Order returned successfully.\n";
    return true;
}





// Mohamed
void OrderList::displayReceipt(int customerID, bool todayOnly) const
{
    string today = getTodayDate();
    
    double receiptTotal = 0;
    int count = 0;

    // receipt header
    cout << "\n===================== Receipt =====================\n";
    cout << "Customer: " << customerID << endl;
    if (todayOnly)
        cout << "Showing: today's orders (" << today << ")\n";
    else
        cout << "Showing: all orders\n";
    cout << "---------------------------------------------------\n";

    // table header
    cout << left
         << setw(9)  << "OrderID"
         << setw(15) << "Product"
         << setw(6)  << "Size"
         << setw(10) << "Quantity"
         << setw(11) << "UnitPrice"
         << "Total" << endl;



    OrderNode* current = head;
    while ( current != nullptr )
    {
        int customer = current->order.getCustomerID();
        string date = current->order.getDate();

        if (customer == customerID )
        {
            if ( !todayOnly || today == date )
            {
                // calculate item total, ( ordered quantity - returned quantity) * unit price
                double itemTotal = (current->order.getQuantity() - current->order.getReturnedQty()) * current->order.getUnitPrice();
                

                cout << left
                     << setw(9)  << current->order.getOrderID()
                     << setw(15) << current->order.getProductName()
                     << setw(6)  << current->order.getSize()
                     << setw(10) << (current->order.getQuantity() - current->order.getReturnedQty())
                     << setw(11) << current->order.getUnitPrice()
                     << itemTotal << endl;
                
                // if some product was returned, say so
                if (current->order.getReturnedQty() > 0)
                    cout << "         (" << current->order.getReturnedQty() << " returned)\n";
                
                // calculate receipt total and order count
                receiptTotal += itemTotal;
                count++;
            }
        }

        current = current->next;
    }

    // table ending
    cout << "---------------------------------------------------\n";
    if ( count == 0 && todayOnly ) cout << "No orders to display today\n";
    else if ( count == 0 ) cout << "No orders to display\n";
    else cout << "Total: " << receiptTotal << " EGP\n";
    cout << "===================================================\n";
}

int readInt()
{
    int value = 0;
    cin >> value;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return 0;   // 0 is rejected by every check you have
    }
    return value;
}