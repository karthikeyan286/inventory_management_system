
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
};

void addProduct();
void viewProducts();
void searchProduct();
void updateProduct();
void deleteProduct();
void sellProduct();

int main() {
    int choice;

    while (1) {
        printf("\n====================================\n");
        printf("    INVENTORY MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("1. Add Product\n");
        printf("2. View Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product\n");
        printf("5. Delete Product\n");
        printf("6. Sell Product\n");
        printf("7. Exit\n");
        printf("====================================\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: addProduct(); break;
            case 2: viewProducts(); break;
            case 3: searchProduct(); break;
            case 4: updateProduct(); break;
            case 5: deleteProduct(); break;
            case 6: sellProduct(); break;
            case 7:
                printf("Thank you for using the system!\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

// Add a new product
void addProduct() {
    struct Product p, temp;
    FILE *fp = fopen("products.dat", "ab+");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Product ID: ");
    scanf("%d", &p.id);

    rewind(fp);
    while (fread(&temp, sizeof(temp), 1, fp) == 1) {
        if (temp.id == p.id) {
            printf("Product ID already exists!\n");
            fclose(fp);
            return;
        }
    }

    printf("Enter Product Name: ");
    scanf(" %49[^\n]", p.name);

    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);

    printf("Enter Price: ");
    scanf("%f", &p.price);

    if (p.quantity < 0 || p.price < 0) {
        printf("Quantity and price cannot be negative!\n");
        fclose(fp);
        return;
    }

    fseek(fp, 0, SEEK_END);
    fwrite(&p, sizeof(p), 1, fp);

    printf("Product added successfully!\n");
    fclose(fp);
}

// Display all products
void viewProducts() {
    struct Product p;
    FILE *fp = fopen("products.dat", "rb");

    if (fp == NULL) {
        printf("No products found!\n");
        return;
    }

    printf("\nID\tName\t\tQuantity\tPrice\n");
    printf("---------------------------------------------\n");

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        printf("%d\t%-15s\t%d\t\t%.2f\n",
               p.id, p.name, p.quantity, p.price);
    }

    fclose(fp);
}

// Search a product
void searchProduct() {
    struct Product p;
    int id, found = 0;

    FILE *fp = fopen("products.dat", "rb");

    if (fp == NULL) {
        printf("No products found!\n");
        return;
    }

    printf("Enter Product ID to search: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        if (p.id == id) {
            printf("\nProduct Found!\n");
            printf("ID: %d\n", p.id);
            printf("Name: %s\n", p.name);
            printf("Quantity: %d\n", p.quantity);
            printf("Price: %.2f\n", p.price);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Product not found!\n");

    fclose(fp);
}

// Update product details
void updateProduct() {
    struct Product p;
    int id, found = 0;

    FILE *fp = fopen("products.dat", "rb+");

    if (fp == NULL) {
        printf("No products found!\n");
        return;
    }

    printf("Enter Product ID to update: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        if (p.id == id) {
            printf("Enter new name: ");
            scanf(" %49[^\n]", p.name);

            printf("Enter new quantity: ");
            scanf("%d", &p.quantity);

            printf("Enter new price: ");
            scanf("%f", &p.price);

            if (p.quantity < 0 || p.price < 0) {
                printf("Invalid quantity or price!\n");
                fclose(fp);
                return;
            }

            fseek(fp, -(long)sizeof(p), SEEK_CUR);
            fwrite(&p, sizeof(p), 1, fp);

            printf("Product updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Product not found!\n");

    fclose(fp);
}

// Delete a product
void deleteProduct() {
    struct Product p;
    int id, found = 0;

    FILE *fp = fopen("products.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("File error!\n");
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }

    printf("Enter Product ID to delete: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        if (p.id == id) {
            found = 1;
        } else {
            fwrite(&p, sizeof(p), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove("products.dat");
        rename("temp.dat", "products.dat");
        printf("Product deleted successfully!\n");
    } else {
        remove("temp.dat");
        printf("Product not found!\n");
    }
}

// Sell a product
void sellProduct() {
    struct Product p;
    int id, quantity, found = 0;

    FILE *fp = fopen("products.dat", "rb+");

    if (fp == NULL) {
        printf("No products found!\n");
        return;
    }

    printf("Enter Product ID: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        if (p.id == id) {
            found = 1;

            printf("Available stock: %d\n", p.quantity);
            printf("Enter quantity to sell: ");
            scanf("%d", &quantity);

            if (quantity <= 0) {
                printf("Enter a valid quantity!\n");
            }
            else if (quantity > p.quantity) {
                printf("Insufficient stock!\n");
            }
            else {
                p.quantity -= quantity;

                fseek(fp, -(long)sizeof(p), SEEK_CUR);
                fwrite(&p, sizeof(p), 1, fp);

                printf("Sale successful!\n");
                printf("Total Amount: Rs. %.2f\n",
                       quantity * p.price);
                printf("Remaining Stock: %d\n", p.quantity);
            }
            break;
        }
    }

    if (!found)
        printf("Product not found!\n");

    fclose(fp);
}
