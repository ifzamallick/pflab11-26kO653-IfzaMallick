#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int hour;
    int minute;
    float temperature;
} Reading;

void addReading(Reading **arr, int *n) {
    int h, m;
    float t;

    printf("Enter hour (0-23): ");
    scanf("%d", &h);
    printf("Enter minute (0-59): ");
    scanf("%d", &m);
    printf("Enter temperature (C): ");
    scanf("%f", &t);

    if (h < 0 || h > 23 || m < 0 || m > 59) {
        printf("Invalid time! Reading rejected.\n");
        return;
    }

    if (*n > 0) {
        int prevMins = (*arr)[*n - 1].hour * 60 + (*arr)[*n - 1].minute;
        int curMins = h * 60 + m;
        if (curMins < prevMins) {
            printf("Time is earlier than previous reading! Rejected.\n");
            return;
        }
    }

    *arr = (Reading *)realloc(*arr, (*n + 1) * sizeof(Reading));
    (*arr)[*n].hour = h;
    (*arr)[*n].minute = m;
    (*arr)[*n].temperature = t;
    (*n)++;
    printf("Reading added.\n");
}

void deleteReading(Reading **arr, int *n) {
    if (*n == 0) {
        printf("No readings to delete.\n");
        return;
    }

    int idx;
    printf("Enter reading number to delete (1 to %d): ", *n);
    scanf("%d", &idx);

    if (idx < 1 || idx > *n) {
        printf("Invalid reading number!\n");
        return;
    }

    for (int i = idx - 1; i < *n - 1; i++) {
        (*arr)[i] = (*arr)[i + 1];
    }

    (*n)--;
    if (*n > 0) {
        *arr = (Reading *)realloc(*arr, (*n) * sizeof(Reading));
    } else {
        free(*arr);
        *arr = NULL;
    }
    printf("Reading deleted.\n");
}

void showReport(Reading *arr, int n, float highThresh, float lowThresh) {
    if (n == 0) {
        printf("No readings recorded.\n");
        return;
    }

    printf("\n--- All Readings ---\n");
    for (int i = 0; i < n; i++) {
        printf("%d. %02d:%02d -> %.2f C\n", i + 1, arr[i].hour, arr[i].minute, arr[i].temperature);
    }

    int maxIdx = 0, minIdx = 0;
    int highCount = 0, lowCount = 0;
    float sum = 0.0;
    int curStreak = 0, maxStreak = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i].temperature > arr[maxIdx].temperature) {
            maxIdx = i;
        }
        if (arr[i].temperature < arr[minIdx].temperature) {
            minIdx = i;
        }

        if (arr[i].temperature > highThresh) {
            highCount++;
            curStreak++;
            if (curStreak > maxStreak) {
                maxStreak = curStreak;
            }
        } else {
            curStreak = 0;
        }

        if (arr[i].temperature < lowThresh) {
            lowCount++;
        }

        sum += arr[i].temperature;
    }

    float avg = sum / n;
    float range = arr[maxIdx].temperature - arr[minIdx].temperature;

    printf("\n--- Daily Summary ---\n");
    printf("Highest Temp: %.2f C at %02d:%02d\n", arr[maxIdx].temperature, arr[maxIdx].hour, arr[maxIdx].minute);
    printf("Lowest Temp : %.2f C at %02d:%02d\n", arr[minIdx].temperature, arr[minIdx].hour, arr[minIdx].minute);
    printf("Average Temp: %.2f C\n", avg);
    printf("Temp Range  : %.2f C\n", range);
    printf("High Alert Count (> %.1f C): %d\n", highThresh, highCount);
    printf("Low Alert Count (< %.1f C) : %d\n", lowThresh, lowCount);
    printf("Longest High Alert Streak  : %d consecutive readings\n", maxStreak);

    printf("\n--- Sudden Changes (> 5 C) ---\n");
    int foundJump = 0;
    for (int i = 1; i < n; i++) {
        float diff = arr[i].temperature - arr[i - 1].temperature;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff > 5.0) {
            printf("Jump of %.2f C between %02d:%02d and %02d:%02d\n",
                   diff, arr[i - 1].hour, arr[i - 1].minute, arr[i].hour, arr[i].minute);
            foundJump = 1;
        }
    }
    if (!foundJump) {
        printf("None\n");
    }
}

int main() {
    float highThresh, lowThresh;
    int initCount;

    printf("Enter high alert threshold (C): ");
    scanf("%f", &highThresh);
    printf("Enter low alert threshold (C): ");
    scanf("%f", &lowThresh);
    printf("Enter initial number of readings: ");
    scanf("%d", &initCount);

    Reading *arr = NULL;
    int n = 0;

    if (initCount > 0) {
        arr = (Reading *)malloc(initCount * sizeof(Reading));
        for (int i = 0; i < initCount; i++) {
            int h, m;
            float t;
            printf("\nReading %d - Hour (0-23): ", i + 1);
            scanf("%d", &h);
            printf("Reading %d - Minute (0-59): ", i + 1);
            scanf("%d", &m);
            printf("Reading %d - Temperature (C): ", i + 1);
            scanf("%f", &t);

            if (h < 0 || h > 23 || m < 0 || m > 59) {
                printf("Invalid time! Try again.\n");
                i--;
                continue;
            }
            if (n > 0) {
                int prevMins = arr[n - 1].hour * 60 + arr[n - 1].minute;
                int curMins = h * 60 + m;
                if (curMins < prevMins) {
                    printf("Earlier than previous reading! Try again.\n");
                    i--;
                    continue;
                }
            }

            arr[n].hour = h;
            arr[n].minute = m;
            arr[n].temperature = t;
            n++;
        }
    }

    int choice;
    while (1) {
        printf("\n1. Append Reading\n2. Delete Reading\n3. Show Summary Report\n4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            addReading(&arr, &n);
        } else if (choice == 2) {
            deleteReading(&arr, &n);
        } else if (choice == 3) {
            showReport(arr, n, highThresh, lowThresh);
        } else if (choice == 4) {
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }

    free(arr);
    return 0;
}