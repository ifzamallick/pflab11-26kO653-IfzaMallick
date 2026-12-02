#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int month;
    int year;
} Date;

typedef struct {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    Date expiry;
} Medicine;

int sameName(const char *s1, const char *s2) {
    int i = 0;
    while (s1[i] != '\0' || s2[i] != '\0') {
        if (tolower(s1[i]) != tolower(s2[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

int findMedicine(Medicine *arr, int n, const char *name) {
    for (int i = 0; i < n; i++) {
        if (sameName(arr[i].medicineName, name)) {
            return i;
        }
    }
    return -1;
}

void addMedicine(Medicine **arr, int *n) {
    char name[40];
    printf("Enter Medicine Name: ");
    fgets(name, 40, stdin);
    name[strcspn(name, "\n")] = '\0';

    if (findMedicine(*arr, *n, name) != -1) {
        printf("Error: Medicine already exists!\n");
        return;
    }

    *arr = (Medicine *)realloc(*arr, (*n + 1) * sizeof(Medicine));
    strcpy((*arr)[*n].medicineName, name);

    printf("Quantity Available: ");
    scanf("%d", &(*arr)[*n].quantityAvailable);
    printf("Unit Price: ");
    scanf("%f", &(*arr)[*n].unitPrice);
    printf("Reorder Level: ");
    scanf("%d", &(*arr)[*n].reorderLevel);
    printf("Expiry (mm yyyy): ");
    scanf("%d %d", &(*arr)[*n].expiry.month, &(*arr)[*n].expiry.year);
    getchar();

    (*n)++;
    printf("Medicine added.\n");
}

void removeMedicine(Medicine **arr, int *n) {
    if (*n == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    char name[40];
    printf("Enter Medicine Name to remove: ");
    fgets(name, 40, stdin);
    name[strcspn(name, "\n")] = '\0';

    int idx = findMedicine(*arr, *n, name);
    if (idx == -1) {
        printf("Medicine not found.\n");
        return;
    }

    for (int i = idx; i < *n - 1; i++) {
        (*arr)[i] = (*arr)[i + 1];
    }

    (*n)--;
    if (*n > 0) {
        *arr = (Medicine *)realloc(*arr, (*n) * sizeof(Medicine));
    } else {
        free(*arr);
        *arr = NULL;
    }
    printf("Medicine removed.\n");
}

void sellMedicine(Medicine *arr, int n) {
    if (n == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    char name[40];
    int qty;
    printf("Enter Medicine Name to sell: ");
    fgets(name, 40, stdin);
    name[strcspn(name, "\n")] = '\0';

    int idx = findMedicine(arr, n, name);
    if (idx == -1) {
        printf("Medicine not found.\n");
        return;
    }

    printf("Enter quantity to sell: ");
    scanf("%d", &qty);
    getchar();

    if (qty <= 0) {
        printf("Invalid quantity.\n");
        return;
    }
    if (qty > arr[idx].quantityAvailable) {
        printf("Sale rejected! Only %d units in stock.\n", arr[idx].quantityAvailable);
        return;
    }

    arr[idx].quantityAvailable -= qty;
    float bill = qty * arr[idx].unitPrice;
    printf("Sold %d units of %s. Bill Amount: Rs. %.2f\n", qty, arr[idx].medicineName, bill);
}

void restockMedicine(Medicine *arr, int n) {
    if (n == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    char name[40];
    int qty;
    printf("Enter Medicine Name to restock: ");
    fgets(name, 40, stdin);
    name[strcspn(name, "\n")] = '\0';

    int idx = findMedicine(arr, n, name);
    if (idx == -1) {
        printf("Medicine not found.\n");
        return;
    }

    printf("Enter quantity to add: ");
    scanf("%d", &qty);
    getchar();

    if (qty <= 0) {
        printf("Invalid quantity.\n");
        return;
    }

    arr[idx].quantityAvailable += qty;
    printf("Restocked. New quantity of %s: %d\n", arr[idx].medicineName, arr[idx].quantityAvailable);
}

void searchMedicine(Medicine *arr, int n) {
    char name[40];
    printf("Enter Medicine Name to search: ");
    fgets(name, 40, stdin);
    name[strcspn(name, "\n")] = '\0';

    int idx = findMedicine(arr, n, name);
    if (idx == -1) {
        printf("Medicine not found.\n");
        return;
    }

    printf("Name: %s | Qty: %d | Price: Rs. %.2f | Reorder: %d | Expiry: %02d/%04d\n",
           arr[idx].medicineName, arr[idx].quantityAvailable, arr[idx].unitPrice,
           arr[idx].reorderLevel, arr[idx].expiry.month, arr[idx].expiry.year);
}

void checkExpiry(Medicine *arr, int n) {
    if (n == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    int curM, curY;
    printf("Enter current month and year (mm yyyy): ");
    scanf("%d %d", &curM, &curY);
    getchar();

    int curTotal = curY * 12 + curM;

    printf("\n--- Expired Medicines ---\n");
    int expFound = 0;
    for (int i = 0; i < n; i++) {
        int expTotal = arr[i].expiry.year * 12 + arr[i].expiry.month;
        if (expTotal < curTotal) {
            printf("%s (Expired: %02d/%04d)\n", arr[i].medicineName, arr[i].expiry.month, arr[i].expiry.year);
            expFound = 1;
        }
    }
    if (!expFound) {
        printf("None\n");
    }

    printf("\n--- Expiring Within Next 3 Months ---\n");
    int soonFound = 0;
    for (int i = 0; i < n; i++) {
        int expTotal = arr[i].expiry.year * 12 + arr[i].expiry.month;
        int diff = expTotal - curTotal;
        if (diff >= 0 && diff <= 3) {
            printf("%s (Expires: %02d/%04d)\n", arr[i].medicineName, arr[i].expiry.month, arr[i].expiry.year);
            soonFound = 1;
        }
    }
    if (!soonFound) {
        printf("None\n");
    }
}

void showInventory(Medicine *arr, int n) {
    if (n == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    float totalVal = 0.0;
    int maxIdx = 0;

    printf("\n%-20s | %-6s | %-10s | %-8s | %-10s\n", "Medicine", "Qty", "Price", "Reorder", "Expiry");
    printf("-----------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        float val = arr[i].quantityAvailable * arr[i].unitPrice;
        totalVal += val;

        if (val > arr[maxIdx].quantityAvailable * arr[maxIdx].unitPrice) {
            maxIdx = i;
        }

        printf("%-20s | %-6d | %-10.2f | %-8d | %02d/%04d\n",
               arr[i].medicineName, arr[i].quantityAvailable, arr[i].unitPrice,
               arr[i].reorderLevel, arr[i].expiry.month, arr[i].expiry.year);
    }

    printf("\nTotal Inventory Value: Rs. %.2f\n", totalVal);
    printf("Highest Stock Value : %s (Rs. %.2f)\n",
           arr[maxIdx].medicineName, arr[maxIdx].quantityAvailable * arr[maxIdx].unitPrice);

    printf("\n--- Low Stock Alerts ---\n");
    int lowFound = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i].quantityAvailable < arr[i].reorderLevel) {
            printf("LOW STOCK: %s (Qty: %d, Reorder Level: %d)\n",
                   arr[i].medicineName, arr[i].quantityAvailable, arr[i].reorderLevel);
            lowFound = 1;
        }
    }
    if (!lowFound) {
        printf("None\n");
    }
}

int main() {
    Medicine *arr = (Medicine *)malloc(sizeof(Medicine));
    int n = 0;
    int choice;

    while (1) {
        printf("\n1. Add Medicine\n2. Remove Medicine\n3. Sell Medicine\n4. Restock Medicine\n5. Search Medicine\n6. Check Expiry\n7. Show Summary & Alerts\n8. Exit & Display Complete Inventory\nChoice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            addMedicine(&arr, &n);
        } else if (choice == 2) {
            removeMedicine(&arr, &n);
        } else if (choice == 3) {
            sellMedicine(arr, n);
        } else if (choice == 4) {
            restockMedicine(arr, n);
        } else if (choice == 5) {
            searchMedicine(arr, n);
        } else if (choice == 6) {
            checkExpiry(arr, n);
        } else if (choice == 7) {
            showInventory(arr, n);
        } else if (choice == 8) {
            showInventory(arr, n);
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }

    free(arr);
    return 0;
}