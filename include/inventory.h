#ifndef INVENTORY_H
#define INVENTORY_H

#define MAX_NAME 50
#define DATA_FILE "data/inventory.dat"
#define HISTORY_FILE "data/history.dat"

// Defining the Product structure
typedef struct {
    int id;
    char name[MAX_NAME];
    int quantity;
    float price;
} Product;

// Defining the Transaction structure for history
typedef struct {
    char date[30];     // Increased from 20 to 30 for safety
    int productId;
    char type[15];     // "STOCK_IN", "STOCK_OUT", etc.
    int quantity;
} Transaction;
// --- Function Prototypes ---

// Menu/UI
void showDashboard();

// Core Logic
void addProduct();
void viewProducts();
void searchProduct();
void updateStock();
void deleteProduct();

// Alerts & History
void checkLowStock();
void recordTransaction(int id, char* type, int qty);
void viewHistory();

#endif
