#pragma once

#include "inventory.h"

const int MAX_SALES = 500;

// Sales data is defined once in main.cpp
extern string salesHistory[MAX_SALES];
extern int salesCount;

void recordSale();
void viewSalesHistory();
void loadSalesHistory();
void saveSalesHistory();