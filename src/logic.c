#include <stdio.h>
#include <stdlib.h>
#include <time.h> 
#include "../include/inventory.h"

// 1. DASHBOARD
void showDashboard() {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) { printf("\nNo data.\n"); return; }
    Product p;
    float totalValue = 0; int totalItems = 0;
    while(fread(&p, sizeof(Product), 1, fp)) {
        totalItems += p.quantity;
        totalValue += (p.quantity * p.price);
    }
    printf("\n--- DASHBOARD ---\nTotal Items: %d\nTotal Value: $%.2f\n", totalItems, totalValue);
    fclose(fp);
}

// 2. ADD PRODUCT
void addProduct() {
    FILE *fp = fopen(DATA_FILE, "ab");
    if (fp == NULL) return;
    Product p;
    printf("ID: "); scanf("%d", &p.id);
    printf("Name: "); scanf("%s", p.name);
    printf("Qty: "); scanf("%d", &p.quantity);
    printf("Price: "); scanf("%f", &p.price);
    fwrite(&p, sizeof(Product), 1, fp);
    fclose(fp);
    recordTransaction(p.id, "ADD", p.quantity);
    printf("Saved!\n");
}

// 3. VIEW ALL
void viewProducts() {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) return;
    Product p;
    printf("\n%-5s %-20s %-10s %-10s\n", "ID", "Name", "Qty", "Price");
    while(fread(&p, sizeof(Product), 1, fp)) {
        printf("%-5d %-20s %-10d %-10.2f\n", p.id, p.name, p.quantity, p.price);
    }
    fclose(fp);
}

// 4. SEARCH
void searchProduct() {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) return;
    int id; int found = 0; Product p;
    printf("Enter ID to search: "); scanf("%d", &id);
    while(fread(&p, sizeof(Product), 1, fp)) {
        if(p.id == id) {
            printf("Found: %s | Qty: %d\n", p.name, p.quantity);
            found = 1; break;
        }
    }
    if(!found) printf("Not found.\n");
    fclose(fp);
}

// 5. UPDATE STOCK
void updateStock() {
    FILE *fp = fopen(DATA_FILE, "rb");
    FILE *ft = fopen("data/temp.dat", "wb");
    int id, found = 0, choice, amt; Product p;
    printf("ID to update: "); scanf("%d", &id);
    while(fread(&p, sizeof(Product), 1, fp)) {
        if(p.id == id) {
            found = 1;
            printf("1: In, 2: Out: "); scanf("%d", &choice);
            printf("Amt: "); scanf("%d", &amt);
            if(choice == 1) p.quantity += amt; else p.quantity -= amt;
            recordTransaction(p.id, "UPDATE", amt);
        }
        fwrite(&p, sizeof(Product), 1, ft);
    }
    fclose(fp); fclose(ft);
    remove(DATA_FILE); rename("data/temp.dat", DATA_FILE);
}

// 6. DELETE
void deleteProduct() {
    FILE *fp = fopen(DATA_FILE, "rb");
    FILE *ft = fopen("data/temp.dat", "wb");
    int id, found = 0; Product p;
    printf("ID to delete: "); scanf("%d", &id);
    while(fread(&p, sizeof(Product), 1, fp)) {
        if(p.id == id) found = 1;
        else fwrite(&p, sizeof(Product), 1, ft);
    }
    fclose(fp); fclose(ft);
    remove(DATA_FILE); rename("data/temp.dat", DATA_FILE);
    if(found) printf("Product name: %s\nProduct ID: %d \nsuccessfully deleted\n", p.name,p.id);
}

// 7. LOW STOCK
void checkLowStock() {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) return;
    Product p;
    while(fread(&p, sizeof(Product), 1, fp)) {
        if(p.id != 0 && p.quantity < 5) printf("Product name: %s\nProduct ID: %d\nProduct Quantity: %d", p.name, p.id,p.quantity);
    }
    fclose(fp);
}

// 8. RECORD & HISTORY
void recordTransaction(int id, char* type, int qty) {
    FILE *fp = fopen(HISTORY_FILE, "ab");
    if (fp == NULL) return;

    Transaction t = {0}; // This clears the memory so no "garbage" exists
    t.productId = id;
    t.quantity = qty;
    
    // Copy the type safely
    snprintf(t.type, sizeof(t.type), "%s", type);

    // Get current time
    time_t now = time(NULL);
    struct tm *t_struct = localtime(&now);
    // Format: 2026-01-18 10:30
    strftime(t.date, sizeof(t.date), "%Y-%m-%d %H:%M", t_struct);

    fwrite(&t, sizeof(Transaction), 1, fp);
    fclose(fp);
}

void viewHistory() {
    FILE *fp = fopen(HISTORY_FILE, "rb");
    if (fp == NULL) {
        printf("\nNo history found.\n");
        return;
    }

    Transaction t;
    printf("\n--- TRANSACTION HISTORY ---\n");
    printf("%-18s | %-5s | %-12s | %-5s\n", "Date & Time", "ID", "Action", "Qty");
    printf("------------------------------------------------------------\n");

    while(fread(&t, sizeof(Transaction), 1, fp)) {
        // Only print if the ID is valid (basic filter for corrupted data)
        if(t.productId != 0) {
            printf("%-18s | %-5d | %-12s | %-5d\n", t.date, t.productId, t.type, t.quantity);
        }
    }
    fclose(fp);
}