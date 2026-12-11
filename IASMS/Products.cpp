#include <iostream>
#include <fstream>
#include <string>

#include "Products.h"

using namespace std;

void addProduct()
{
    if (productCount >= MAX_PRODUCTS) {
        cout << "Inventory is full.\n";
        return;
    }

    cout << "Enter product name: ";
    getline(cin >> ws, productNames[productCount]);

    cout << "Enter product quantity: ";
    cin >> productQuantities[productCount];

    cout << "Enter price: $";
    cin >> productPrices[productCount];

    productIds[productCount] = nextProductId;
    nextProductId++;

    productCount++;

    cout << "Product added.\n";
}

void viewProducts()
{
    if (productCount == 0) {
        cout << "No products have been added yet.\n";
        return;
    }

    for (int i = 0; i < productCount; i++) {
        cout << "Product ID: " << productIds[i] << '\n';
        cout << "Product Name: " << productNames[i] << '\n';
        cout << "Product Quantity: " << productQuantities[i] << '\n';
        cout << "Price: $" << productPrices[i] << endl;
        cout << endl;
    }
}

void checkLowStock()
{
    int temp = 0;

    cout << "Enter stock threshold: ";
    cin >> temp;

    bool foundProduct = false;

    for (int i = 0; i < productCount; i++) {
        if (productQuantities[i] <= temp) {
            cout << "\n==============================\n";
            cout << "       LOW STOCK ALERT\n";
            cout << "==============================\n";
            cout << "Product Name: " << productNames[i] << '\n';
            cout << "Product Quantity: " << productQuantities[i] << '\n';
            cout << "Price: $" << productPrices[i] << '\n';

            foundProduct = true;
        }
    }

    if (!foundProduct) {
        cout << "No products are at or below that stock level.\n";
    }
}

void loadProducts()
{
    // Load product data from a file.
    ifstream file("products.txt");

    // No file yet is normal the first time the program runs.
    if (!file) {
        return;
    }

    productCount = 0;
    nextProductId = 1;

    int id;
    string name;
    int quantity;
    double price;

    // Each row contains: ID, quoted name, quantity, price
    while (file >> id >> name >> quantity >> price) {
        if (productCount >= MAX_PRODUCTS) {
            cout << "Product limit reached. Some saved products were not loaded.\n";
            break;
        }

        productIds[productCount] = id;
        productNames[productCount] = name;
        productQuantities[productCount] = quantity;
        productPrices[productCount] = price;
        productCount++;

        if (id >= nextProductId) {
            nextProductId = id + 1;
        }
    }

    if (file.bad()) {
        cout << "There was a problem reading products.txt.\n";
    }

}

void saveProducts()
{
    // Save product data to a file.
    ofstream file("products.txt");

    if (!file) {
        cout << "Could not open products.txt for saving.\n";
        return;
    }

    for (int i = 0; i < productCount; i++) {
        file << productIds[i] << ' '
            << productNames[i] << ' '
            << productQuantities[i] << ' '
            << productPrices[i] << '\n';
    }

    if (!file) {
        cout << "There was a problem writing products.txt.\n";
    }
}
