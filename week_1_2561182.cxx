#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    int id;
    char name[30];
    int qty;
    float price;
    float total;
};

void addProducts();
void displayProducts();
void searchProduct();

int main() {
    int choice;
    while (1) {
        printf("\n--- Shop Management System ---");
        printf("\n1. Add 5 Products & Save to File");
        printf("\n2. Display All Products & Total Bill");
        printf("\n3. Search Product by ID");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addProducts(); break;
            case 2: displayProducts(); break;
            case 3: searchProduct(); break;
            case 4: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

void addProducts() {
    struct Product p;
    FILE *fp = fopen("shop.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < 5; i++) {
        printf("\nEnter details for Product %d\n", i + 1);
        printf("Product ID: ");
        scanf("%d", &p.id);
        printf("Product Name: ");
        scanf("%s", p.name);
        printf("Quantity: ");
        scanf("%d", &p.qty);
        printf("Price: ");
        scanf("%f", &p.price);
        
        // Calculate Total Price
        p.total = p.qty * p.price;

        // Write to file
        fprintf(fp, "%d %s %d %.2f %.2f\n", p.id, p.name, p.qty, p.price, p.total);
    }

    fclose(fp);
    printf("\nData saved successfully!\n");
}

void displayProducts() {
    struct Product p;
    float grandTotal = 0;
    FILE *fp = fopen("shop.txt", "r");

    if (fp == NULL) {
        printf("\nNo records found. Please add products first.\n");
        return;
    }

    printf("\n%-10s %-20s %-10s %-10s %-10s\n", "ID", "Name", "Qty", "Price", "Total");
    printf("------------------------------------------------------------\n");

    while (fscanf(fp, "%d %s %d %f %f", &p.id, p.name, &p.qty, &p.price, &p.total) != EOF) {
        printf("%-10d %-20s %-10d %-10.2f %-10.2f\n", p.id, p.name, p.qty, p.price, p.total);
        grandTotal += p.total;
    }

    printf("------------------------------------------------------------\n");
    printf("Grand Total Bill: %.2f\n", grandTotal);
    fclose(fp);
}

void searchProduct() {
    struct Product p;
    int searchId, found = 0;
    FILE *fp = fopen("shop.txt", "r");

    if (fp == NULL) {
        printf("\nNo records found.\n");
        return;
    }

    printf("\nEnter Product ID to search: ");
    scanf("%d", &searchId);

    while (fscanf(fp, "%d %s %d %f %f", &p.id, p.name, &p.qty, &p.price, &p.total) != EOF) {
        if (p.id == searchId) {
            printf("\nProduct Found!");
            printf("\nID: %d\nName: %s\nQuantity: %d\nPrice: %.2f\nTotal: %.2f\n", 
                    p.id, p.name, p.qty, p.price, p.total);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nProduct with ID %d not found.\n", searchId);
    }
    fclose(fp);
}
