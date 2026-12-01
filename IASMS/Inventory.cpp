#include "Products.h"
#include <iostream>
#include <string>
#include <fstream>



using namespace std;


// Constants
const int MAX_PRODUCTS = 100;
const int MAX_SALES = 500;


// Product arrays and variables defined in main.cpp
extern int productIds[];
extern string productNames[];
extern int productQuantities[];
extern double productPrices[];
extern int productCount;
extern int nextProductId;

// Function definitions
void addProduct()
{
    char opt = 'y';
    while (opt == 'y') {
        if (productCount >= MAX_PRODUCTS) {
            cout << "Inventory is full." << endl;
            return;
        }

        cout << "Enter product name: " << endl;

        getline(cin >> ws, productNames[productCount]); // cin >> ws skips left over data from previous cin

        cout << "Enter quantity: ";
        cin >> productQuantities[productCount];

        cout << "Enter price: $";
        cin >> productPrices[productCount];

        productIds[productCount] = nextProductId;
        nextProductId++;
        productCount++;

        cout << "Product added.\n";
        cout << "Do you wish to add another product ? (y/n) : ";
        cin >> opt;
    }
    
}


void viewProducts()
{
    cout << endl;
    if (productCount == 0) {
        cout << "No products have been added yet.\n";
        return;
    }

    for (int i = 0; i < productCount; i++) {
        cout << "Product ID: " << productIds[i] << endl;;
        cout << "Name: " << productNames[i] << endl;
        cout << "Quantity: " << productQuantities[i] << endl;
        cout << "Price: $" << productPrices[i] << endl;
    }
}

void checkLowStock()
{
    // Show products below the low-stock threshold
}

void saveProducts() {
    ofstream file("Products.txt");

    if (!file)
    {
        cout << "Could not open file for saving.";
        return;
    }

    for (int i = 0; i < productCount; i++)
    {
        file << productIds[i] << "|"
            << productNames[i] << "|"
            << productQuantities[i] << "|"
            << productPrices[i] << endl;
    }
}
