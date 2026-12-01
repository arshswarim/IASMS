#include <iostream>
#include <fstream>
#include <string>

#include "Products.h"
#include "Sales.h"

using namespace std;

// Product arrays
int productIds[MAX_PRODUCTS];
string productNames[MAX_PRODUCTS];
int productQuantities[MAX_PRODUCTS];
double productPrices[MAX_PRODUCTS];
int productCount = 0;
int nextProductId = 1;

// Sales-history array
string salesHistory[MAX_SALES];
int salesCount = 0;

void displayMenu()
{
    cout << "===============================================" << endl;
    cout << "|     Inventory & Sales Management System     |" << endl;
    cout << "===============================================" << endl;
    cout << endl;
    cout << "  1.    Add a Product" << endl;
    cout << "  2.    View all Products" << endl;
    cout << "  3.    Check Low Stock Products" << endl;
    cout << "  4.    Record a Sale" << endl;
    cout << "  5.    View Sales History" << endl;
    cout << "  6.    Exit" << endl;
    cout << endl;
    cout << "Enter your choice: ";
}

int main()
{
    loadProducts();
    loadSalesHistory();

    int choice;

    do {
        displayMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            addProduct();
            break;
        case 2:
            viewProducts();
            break;
        case 3:
            checkLowStock();
            break;
        case 4:
            recordSale();
            break;
        case 5:
            viewSalesHistory();
            break;
        case 6:
            saveProducts();
            saveSalesHistory();
            cout << "Exiting library management system..." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 6);

    return 0;
}