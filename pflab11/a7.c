#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int month, int year) {
    if (month == 2) {
        return isLeapYear(year) ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    return 31;
}

void calculateDueDate(Checkout *c) {
    c->dueDate = c->checkoutTime;
    for (int i = 0; i < c->returnDueDays; i++) {
        c->dueDate.day++;
        if (c->dueDate.day > daysInMonth(c->dueDate.month, c->dueDate.year)) {
            c->dueDate.day = 1;
            c->dueDate.month++;
            if (c->dueDate.month > 12) {
                c->dueDate.month = 1;
                c->dueDate.year++;
            }
        }
    }
}

int countMemberBooks(Checkout *arr, int n, const char *id) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].memberID, id) == 0) {
            count++;
        }
    }
    return count;
}

int isAfter(Date d1, Date d2) {
    if (d1.year != d2.year) return d1.year > d2.year;
    if (d1.month != d2.month) return d1.month > d2.month;
    return d1.day > d2.day;
}

int daysLate(Date due, Date today) {
    int days = 0;
    Date temp = due;
    while (isAfter(today, temp)) {
        temp.day++;
        if (temp.day > daysInMonth(temp.month, temp.year)) {
            temp.day = 1;
            temp.month++;
            if (temp.month > 12) {
                temp.month = 1;
                temp.year++;
            }
        }
        days++;
    }
    return days;
}

void addCheckout(Checkout **arr, int *n) {
    char id[10];
    printf("Enter Member ID: ");
    scanf("%s", id);
    getchar();

    if (countMemberBooks(*arr, *n, id) >= 3) {
        printf("Error: Member %s already has 3 books checked out!\n", id);
        return;
    }

    *arr = (Checkout *)realloc(*arr, (*n + 1) * sizeof(Checkout));
    strcpy((*arr)[*n].memberID, id);

    printf("Enter Book Title: ");
    fgets((*arr)[*n].bookTitle, 60, stdin);
    (*arr)[*n].bookTitle[strcspn((*arr)[*n].bookTitle, "\n")] = '\0';

    printf("Enter Checkout Date (dd mm yyyy): ");
    scanf("%d %d %d", &(*arr)[*n].checkoutTime.day, &(*arr)[*n].checkoutTime.month, &(*arr)[*n].checkoutTime.year);

    printf("Enter Return Period (days): ");
    scanf("%d", &(*arr)[*n].returnDueDays);
    getchar();

    calculateDueDate(&(*arr)[*n]);
    (*n)++;
    printf("Checkout recorded.\n");
}

void returnBook(Checkout **arr, int *n) {
    if (*n == 0) {
        printf("No checkouts to return.\n");
        return;
    }

    int idx;
    printf("Enter record number to return (1 to %d): ", *n);
    scanf("%d", &idx);
    getchar();

    if (idx < 1 || idx > *n) {
        printf("Invalid record number!\n");
        return;
    }

    for (int i = idx - 1; i < *n - 1; i++) {
        (*arr)[i] = (*arr)[i + 1];
    }

    (*n)--;
    if (*n > 0) {
        *arr = (Checkout *)realloc(*arr, (*n) * sizeof(Checkout));
    } else {
        free(*arr);
        *arr = NULL;
    }
    printf("Book returned.\n");
}

void checkOverdue(Checkout *arr, int n) {
    if (n == 0) {
        printf("No active checkouts.\n");
        return;
    }

    Date today;
    printf("Enter today's date (dd mm yyyy): ");
    scanf("%d %d %d", &today.day, &today.month, &today.year);
    getchar();

    int found = 0;
    printf("\n--- Overdue Books ---\n");
    for (int i = 0; i < n; i++) {
        if (isAfter(today, arr[i].dueDate)) {
            int late = daysLate(arr[i].dueDate, today);
            int fine = late * 20;
            printf("Book: %s | Member: %s | Due: %02d/%02d/%04d | Days Late: %d | Fine: Rs. %d\n",
                   arr[i].bookTitle, arr[i].memberID,
                   arr[i].dueDate.day, arr[i].dueDate.month, arr[i].dueDate.year,
                   late, fine);
            found = 1;
        }
    }
    if (!found) {
        printf("No overdue books.\n");
    }
}

void showMemberCounts(Checkout *arr, int n) {
    if (n == 0) {
        printf("No active checkouts.\n");
        return;
    }

    printf("\n--- Books Checked Out Per Member ---\n");
    for (int i = 0; i < n; i++) {
        int seen = 0;
        for (int j = 0; j < i; j++) {
            if (strcmp(arr[i].memberID, arr[j].memberID) == 0) {
                seen = 1;
                break;
            }
        }
        if (!seen) {
            printf("Member %s: %d book(s)\n", arr[i].memberID, countMemberBooks(arr, n, arr[i].memberID));
        }
    }
}

void showTable(Checkout *arr, int n) {
    if (n == 0) {
        printf("No checkout records.\n");
        return;
    }

    printf("\n%-4s | %-25s | %-10s | %-12s | %-12s\n", "No.", "Book Title", "Member ID", "Checkout", "Due Date");
    printf("-------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-4d | %-25s | %-10s | %02d/%02d/%04d   | %02d/%02d/%04d\n",
               i + 1, arr[i].bookTitle, arr[i].memberID,
               arr[i].checkoutTime.day, arr[i].checkoutTime.month, arr[i].checkoutTime.year,
               arr[i].dueDate.day, arr[i].dueDate.month, arr[i].dueDate.year);
    }
}

int main() {
    Checkout *arr = (Checkout *)malloc(sizeof(Checkout));
    int n = 0;
    int choice;

    while (1) {
        printf("\n1. Add Checkout\n2. Return Book\n3. Check Overdue & Fines\n4. Books Per Member\n5. Show All Records\n6. Exit\nChoice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            addCheckout(&arr, &n);
        } else if (choice == 2) {
            returnBook(&arr, &n);
        } else if (choice == 3) {
            checkOverdue(arr, n);
        } else if (choice == 4) {
            showMemberCounts(arr, n);
        } else if (choice == 5) {
            showTable(arr, n);
        } else if (choice == 6) {
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }

    free(arr);
    return 0;
}