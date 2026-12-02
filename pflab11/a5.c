#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
} Seat;

int isValidRoll(const char *roll) {
    int len = strlen(roll);
    if (len < 6 || len > 12) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        if (!isalnum(roll[i])) {
            return 0;
        }
    }
    return 1;
}

int isDuplicateRoll(Seat *arr, int count, const char *roll) {
    for (int i = 0; i < count; i++) {
        int j = 0, match = 1;
        while (arr[i].rollNumber[j] != '\0' || roll[j] != '\0') {
            if (tolower(arr[i].rollNumber[j]) != tolower(roll[j])) {
                match = 0;
                break;
            }
            j++;
        }
        if (match) {
            return 1;
        }
    }
    return 0;
}

void sortAndAssignSeats(Seat *arr, int count, int cap) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            int k = 0, swap = 0;
            while (arr[j].rollNumber[k] != '\0' || arr[j + 1].rollNumber[k] != '\0') {
                char c1 = tolower(arr[j].rollNumber[k]);
                char c2 = tolower(arr[j + 1].rollNumber[k]);
                if (c1 > c2) {
                    swap = 1;
                    break;
                } else if (c1 < c2) {
                    break;
                }
                k++;
            }
            if (swap) {
                Seat temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < count; i++) {
        int hall = (i / cap) + 1;
        int seat = (i % cap) + 1;
        arr[i].hallNumber = hall;
        sprintf(arr[i].seatNumber, "H%d-S%02d", hall, seat);
    }
}

void addStudent(Seat **arr, int *count, int cap) {
    char name[100], roll[15];

    printf("Enter student name: ");
    fgets(name, 100, stdin);
    name[strcspn(name, "\n")] = '\0';

    while (1) {
        printf("Enter roll number: ");
        scanf("%s", roll);
        getchar();
        if (!isValidRoll(roll)) {
            printf("Invalid roll number! Must be 6-12 alphanumeric characters.\n");
        } else if (isDuplicateRoll(*arr, *count, roll)) {
            printf("Duplicate roll number! Try again.\n");
        } else {
            break;
        }
    }

    *arr = (Seat *)realloc(*arr, (*count + 1) * sizeof(Seat));
    (*arr)[*count].studentName = (char *)malloc(strlen(name) + 1);
    strcpy((*arr)[*count].studentName, name);
    strcpy((*arr)[*count].rollNumber, roll);
    (*count)++;

    sortAndAssignSeats(*arr, *count, cap);
}

void removeStudent(Seat **arr, int *count, int cap) {
    if (*count == 0) {
        printf("No students to remove.\n");
        return;
    }

    char roll[15];
    printf("Enter roll number to remove: ");
    scanf("%s", roll);
    getchar();

    int found = -1;
    for (int i = 0; i < *count; i++) {
        int j = 0, match = 1;
        while ((*arr)[i].rollNumber[j] != '\0' || roll[j] != '\0') {
            if (tolower((*arr)[i].rollNumber[j]) != tolower(roll[j])) {
                match = 0;
                break;
            }
            j++;
        }
        if (match) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Student not found.\n");
        return;
    }

    free((*arr)[found].studentName);

    for (int i = found; i < *count - 1; i++) {
        (*arr)[i] = (*arr)[i + 1];
    }

    (*count)--;
    if (*count > 0) {
        *arr = (Seat *)realloc(*arr, (*count) * sizeof(Seat));
        sortAndAssignSeats(*arr, *count, cap);
    } else {
        free(*arr);
        *arr = NULL;
    }
    printf("Student removed.\n");
}

void searchStudent(Seat *arr, int count) {
    char roll[15];
    printf("Enter roll number to search: ");
    scanf("%s", roll);
    getchar();

    for (int i = 0; i < count; i++) {
        int j = 0, match = 1;
        while (arr[i].rollNumber[j] != '\0' || roll[j] != '\0') {
            if (tolower(arr[i].rollNumber[j]) != tolower(roll[j])) {
                match = 0;
                break;
            }
            j++;
        }
        if (match) {
            printf("Found: %s | Roll: %s | Seat: %s | Hall: %d\n",
                   arr[i].studentName, arr[i].rollNumber, arr[i].seatNumber, arr[i].hallNumber);
            return;
        }
    }
    printf("Student not found.\n");
}

void displayByHall(Seat *arr, int count) {
    if (count == 0) {
        printf("Seating plan is empty.\n");
        return;
    }

    int curHall = 0;
    for (int i = 0; i < count; i++) {
        if (arr[i].hallNumber != curHall) {
            curHall = arr[i].hallNumber;
            printf("\n--- Hall %d ---\n", curHall);
        }
        printf("Seat: %s | Roll: %s | Name: %s\n",
               arr[i].seatNumber, arr[i].rollNumber, arr[i].studentName);
    }
}

int main() {
    int n, cap;
    printf("Enter hall capacity: ");
    scanf("%d", &cap);
    printf("Enter initial number of students: ");
    scanf("%d", &n);
    getchar();

    Seat *arr = (Seat *)malloc(n * sizeof(Seat));
    int count = 0;

    for (int i = 0; i < n; i++) {
        char name[100], roll[15];
        printf("\nStudent %d Name: ", i + 1);
        fgets(name, 100, stdin);
        name[strcspn(name, "\n")] = '\0';

        while (1) {
            printf("Student %d Roll Number: ", i + 1);
            scanf("%s", roll);
            getchar();
            if (!isValidRoll(roll)) {
                printf("Invalid roll number! Must be 6-12 alphanumeric characters.\n");
            } else if (isDuplicateRoll(arr, count, roll)) {
                printf("Duplicate roll number! Try again.\n");
            } else {
               break;
           }
       }
   arr[count].studentName = (char *)malloc(strlen(name) + 1);
       strcpy(arr[count].studentName, name);
     strcpy(arr[count].rollNumber, roll);
     count++;
   }
    sortAndAssignSeats(arr, count, cap);
    int choice;
    while (1) {        printf("\n1. Add Student\n2. Remove Student\n3. Search Student\n4. Display Seating Plan\n5. Exit\nChoice: ");
        scanf("%d", &choice);
        getchar();
        if (choice == 1) {            addStudent(&arr, &count, cap);
        } else if (choice == 2){
            removeStudent(&arr,&count, cap);
        } else if (choice == 3) {            searchStudent(arr, count);
        } else if (choice == 4) {
            displayByHall(arr, count);        } else if (choice == 5) {
        break;
    } else {
           printf("Invalid choice!\n");
        }    }
    for (int i = 0; i < count; i++) {
        free(arr[i].studentName);

    free(arr);
    return 0;
}