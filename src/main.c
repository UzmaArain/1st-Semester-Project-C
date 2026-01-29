#include <stdio.h>
#include <stdlib.h>
#include "../include/inventory.h"

int main() {
    int choice;

    while (1) {
        printf("\n====================================");
        printf("\n    INVENTORY MANAGEMENT SYSTEM     ");
        printf("\n====================================");
        printf("\n1. View Dashboard");
        printf("\n2. Add New Product");
        printf("\n3. View All Products");
        printf("\n4. Search Product by ID");
        printf("\n5. Update Stock Level");
        printf("\n6. Delete a Product");
        printf("\n7. Check Low Stock Alerts");
        printf("\n8. View Transaction History");
        printf("\n9. Exit");
        printf("\n====================================");
        printf("\nSelect an option (1-9): ");
        
        // Input validation: ensure it's a number
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while(getchar() != '\n'); // Clear the input buffer
            continue;
        }

        switch (choice) {
            case 1: showDashboard(); break;
            case 2: addProduct(); break;
            case 3: viewProducts(); break;
            case 4: searchProduct(); break;
            case 5: updateStock(); break;
            case 6: deleteProduct(); break;
            case 7: checkLowStock(); break;
            case 8: viewHistory(); break;
            case 9: 
                printf("Exiting system. Goodbye!\n");
                exit(0);
            default: 
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}