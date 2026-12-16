
// add this to OrderList.cpp

#include "Order.h"
#include <iostream>
#include <string>
#include <iomanip>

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



    Node* current = head;
    while ( current != nullptr )
    {
        int customer = current->data.getCustomerID();
        string date = current->data.getDate();

        if (customer == customerID )
        {
            if ( !todayOnly || today == date )
            {
                // calculate item total, ( ordered quantity - returned quantity) * unit price
                double itemTotal = (current->data.getQuantity() - current->data.getReturnedQty()) * current->data.getUnitPrice();
                

                cout << left
                     << setw(9)  << current->data.getOrderID()
                     << setw(15) << current->data.getProductName()
                     << setw(6)  << current->data.getSize()
                     << setw(10) << (current->data.getQuantity() - current->data.getReturnedQty())
                     << setw(11) << current->data.getUnitPrice()
                     << itemTotal << endl;
                
                // if some product was returned, say so
                if (current->data.getReturnedQty() > 0)
                    cout << "         (" << current->data.getReturnedQty() << " returned)\n";
                
                // calculate receipt total and order count
                receiptTotal += itemTotal;
                count++;
            }
        }

        current = current->next;
    }

    // ---------- ending ----------
    cout << "---------------------------------------------------\n";
    if ( count == 0 && todayOnly ) cout << "No orders to display today\n";
    else if ( count == 0 ) cout << "No orders to display\n";
    else cout << "Total: " << receiptTotal << " EGP\n";
    cout << "===================================================\n";
}
