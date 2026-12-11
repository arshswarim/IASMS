#include <iostream>
#include <fstream>
#include <string>

#include "Sales.h"

using namespace std;

void recordSale()
{
    // Ask which product and how many units to sell.
    // Check that the product exists and has enough stock.
    // Update the product quantity and add a receipt to salesHistory.

    if (productCount == 0) {
        cout << "There are no products to sell.\n";
        return;
    }

    int id;
    string name;

    cout << "Enter product ID: ";
    cin >> id;

    // Find the product

    int productIndex = -1;

    for (int i = 0; i < productCount; i++) {
        if (productIds[i] == id) {
            productNames[i] == name;
            productIndex = i;
            break;
        }
    }

    if (productIndex == -1) {
        cout << "Product not found." << endl;
        return;
    }

    int quantitySold;
    cout << "Enter quantity to sell: ";
    cin >> quantitySold;

    if (quantitySold <= 0) {
        cout << "Quantity must be greater than zero." << endl;
        return;
    }

    if (quantitySold > productQuantities[productIndex]) {
        cout << "Not enough stock available." << endl;
        return;
    }

    double total = 0;

    total = quantitySold * productPrices[productIndex];

    // Update inventory

    productQuantities[productIndex] -= quantitySold;

    // Save a simple receipt in memory


    if (salesCount < MAX_SALES) {
        salesHistory[salesCount] =
            name + " x " + to_string(quantitySold) +
            " = $" + to_string(total);
        salesCount++;
    }
    else {
        cout << "Sale completed, but sales history is full.\n";
    }

    cout << "\nSale complete!\n";
    cout << "Product: " << id << '\n';
    cout << "Quantity: " << quantitySold << '\n';
    cout << "Total: $" << total << '\n';

}

void viewSalesHistory()
{
    // Loop from 0 to salesCount and display each sale.
    if (salesCount == 0) {
        cout << "No sales have been recorded yet.\n";
        return;
    }

    cout << "\n=== Sales History ===\n";

    for (int i = 0; i < salesCount; i++) {
        cout << i + 1 << ". " << salesHistory[i] << '\n';
    }
}

void loadSalesHistory()
{
    // Load sales records from a file.
    ifstream file("sales.txt");

    if (!file) {
        return;
    }

    salesCount = 0;

    while (salesCount < MAX_SALES &&
        getline(file, salesHistory[salesCount])) {
        salesCount++;
    }

    if (file.bad()) {
        cout << "There was a problem reading sales.txt.\n";
    }

    if (salesCount == MAX_SALES && file.peek() != EOF) {
        cout << "Sales history is full. Some records were not loaded.\n";
    }
}

void saveSalesHistory()
{
    // Save sales records to a file.
    ofstream file("sales.txt");

    if (!file) {
        cout << "Could not open sales.txt for saving.\n";
        return;
    }

    for (int i = 0; i < salesCount; i++) {
        file << salesHistory[i] << '\n';
    }

    if (!file) {
        cout << "There was a problem writing sales.txt.\n";
    }
}
