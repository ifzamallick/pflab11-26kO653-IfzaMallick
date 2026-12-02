#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
} Rental;

int toHours(int dur, char u) {
    if (toupper(u) == 'D') {
        return dur * 24;
    }
    return dur;
}

void addRental(Rental **arr, int *n, int *eFleet, int *sFleet, int *lFleet) {
    char name[50], type, u;
    int dur;

    printf("Enter Customer Name: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Car Type (E = Economy, S = Sedan, L = Luxury): ");
    scanf(" %c", &type);
    type = toupper(type);

    if (type == 'E') {
        if (*eFleet <= 0) {
            printf("No Economy cars available!\n");
            getchar();
            return;
        }
    } else if (type == 'S') {
        if (*sFleet <= 0) {
            printf("No Sedan cars available!\n");
            getchar();
            return;
        }
    } else if (type == 'L') {
        if (*lFleet <= 0) {
            printf("No Luxury cars available!\n");
            getchar();
            return;
        }
    } else {
        printf("Invalid car type!\n");
        getchar();
        return;
    }

    printf("Unit (H = hours, D = days): ");
    scanf(" %c", &u);
    u = toupper(u);

    printf("Duration: ");
    scanf("%d", &dur);
    getchar();

    float rate = 0.0;
    if (type == 'E') {
        rate = (u == 'D') ? 8000.0 : 500.0;
        (*eFleet)--;
    } else if (type == 'S') {
        rate = (u == 'D') ? 12000.0 : 800.0;
        (*sFleet)--;
    } else if (type == 'L') {
        rate = (u == 'D') ? 20000.0 : 1500.0;
        (*lFleet)--;
    }

    float baseCost = rate * dur;
    int hrs = toHours(dur, u);
    float discRate = 0.0;

    if (hrs > 7 * 24) {
        discRate = 0.10;
    } else if (hrs > 3 * 24) {
        discRate = 0.05;
    }

    float discount = baseCost * discRate;
    float afterDisc = baseCost - discount;
    float tax = afterDisc * 0.16;
    float finalCost = afterDisc + tax;

    *arr = (Rental *)realloc(*arr, (*n + 1) * sizeof(Rental));
    strcpy((*arr)[*n].customerName, name);
    (*arr)[*n].carType = type;
    (*arr)[*n].duration = dur;
    (*arr)[*n].unit = u;
    (*arr)[*n].totalCost = finalCost;
    (*n)++;

    printf("\n============================\n");
    printf("       RENTAL INVOICE\n");
    printf("============================\n");
    printf("Customer : %s\n", name);
    printf("Car Type : %c\n", type);
    printf("Duration : %d %c (%d hrs)\n", dur, u, hrs);
    printf("Rate     : Rs. %.2f per %c\n", rate, u);
    printf("Discount : -Rs. %.2f (%.0f%%)\n", discount, discRate * 100);
    printf("Tax (16%%): +Rs. %.2f\n", tax);
    printf("Total    : Rs. %.2f\n", finalCost);
    printf("============================\n");
}

void showSummary(Rental *arr, int n) {
    if (n == 0) {
        printf("No rentals recorded today.\n");
        return;
    }

    int totalHrs = 0;
    int maxHrs = -1;
    Rental *maxPtr = arr;

    float totalRev = 0.0;
    float eRev = 0.0, sRev = 0.0, lRev = 0.0;

    printf("\n--- Customer Costs ---\n");
    for (int i = 0; i < n; i++) {
        Rental *ptr = arr + i;
        int hrs = toHours(ptr->duration, ptr->unit);
        totalHrs += hrs;
        totalRev += ptr->totalCost;

        if (hrs > maxHrs) {
            maxHrs = hrs;
            maxPtr = ptr;
        }

        if (ptr->carType == 'E') {
            eRev += ptr->totalCost;
        } else if (ptr->carType == 'S') {
            sRev += ptr->totalCost;
        } else if (ptr->carType == 'L') {
            lRev += ptr->totalCost;
        }

        printf("%d. %s (%c) -> Rs. %.2f\n", i + 1, ptr->customerName, ptr->carType, ptr->totalCost);
    }

    float avgHrs = (float)totalHrs / n;

    printf("\n--- End of Day Summary ---\n");
    printf("Total Rental Time : %d hours\n", totalHrs);
    printf("Average Duration  : %.2f hours\n", avgHrs);
    printf("Longest Rental    : %s (%d hours)\n", maxPtr->customerName, maxHrs);
    printf("Economy Revenue   : Rs. %.2f\n", eRev);
    printf("Sedan Revenue     : Rs. %.2f\n", sRev);
    printf("Luxury Revenue    : Rs. %.2f\n", lRev);
    printf("Total Day Revenue : Rs. %.2f\n", totalRev);
}

int main() {
    Rental *arr = NULL;
    int n = 0;
    int eFleet = 3, sFleet = 3, lFleet = 2;
    int choice;

    while (1) {
        printf("\n1. Rent a Car\n2. End of Day Summary\n3. Exit\nChoice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            addRental(&arr, &n, &eFleet, &sFleet, &lFleet);
        } else if (choice == 2) {
            showSummary(arr, n);
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }

    free(arr);
    return 0;
}