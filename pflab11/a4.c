#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
} Device;

void toggleDevice(Device *d) {
    if (d->isOn == 1) {
        d->isOn = 0;
        d->level = 0;
    } else {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(Device *d, int newLevel) {
    if (newLevel < 0 || newLevel > 5) {
        printf("Invalid level! Must be between 0 and 5.\n");
        return;
    }
    if (d->isOn == 0) {
        printf("Device is OFF! Turn it ON first.\n");
        return;
    }
    d->level = newLevel;
}

float calculatePowerUsage(Device *d, float hours) {
    if (d->isOn == 1) {
        return d->powerRating * hours * (d->level / 5.0);
    }
    return 0.0;
}

void updateHours(Device *d, float hours) {
    if (d->isOn == 1) {
        d->hoursUsed += hours;
    }
}

void printDeviceStatus(Device *d) {
    char typeStr[10];
    char t = toupper(d->deviceType);
    if (t == 'L') {
        strcpy(typeStr, "Light");
    } else if (t == 'F') {
        strcpy(typeStr, "Fan");
    } else {
        strcpy(typeStr, "AC");
    }

    if (d->isOn == 1) {
        printf("%s [%s] : ON (Level %d) : %.0fW : %.1f hrs\n",
               d->deviceName, typeStr, d->level, d->powerRating, d->hoursUsed);
    } else {
        printf("%s [%s] : OFF (Level %d) : %.0fW : %.1f hrs\n",
               d->deviceName, typeStr, d->level, d->powerRating, d->hoursUsed);
    }
}

void masterOff(Device *devices, int n) {
    for (int i = 0; i < n; i++) {
        (devices + i)->isOn = 0;
        (devices + i)->level = 0;
    }
}

int main() {
    int n;
    printf("Enter number of devices: ");
    scanf("%d", &n);
    getchar();

    Device devices[n];

    for (int i = 0; i < n; i++) {
        printf("\nEnter details for device %d:\n", i + 1);
        printf("Device Name: ");
        fgets(devices[i].deviceName, 30, stdin);
        devices[i].deviceName[strcspn(devices[i].deviceName, "\n")] = '\0';

        printf("Device Type (L/F/C): ");
        scanf(" %c", &devices[i].deviceType);

        printf("Power Rating (Watts): ");
        scanf("%f", &devices[i].powerRating);

        printf("Is ON (1 = ON, 0 = OFF): ");
        scanf("%d", &devices[i].isOn);

        if (devices[i].isOn == 1) {
            printf("Level (0-5): ");
            scanf("%d", &devices[i].level);
        } else {
            devices[i].level = 0;
        }

        printf("Hours Used Today: ");
        scanf("%f", &devices[i].hoursUsed);
        getchar();
    }

    int idx, newLvl;
    float addHrs;

    printf("\nSelect device index to toggle (1 to %d): ", n);
    scanf("%d", &idx);
    if (idx >= 1 && idx <= n) {
        toggleDevice(&devices[idx - 1]);
    }

    printf("Select device index to set level (1 to %d) and new level: ", n);
    scanf("%d %d", &idx, &newLvl);
    if (idx >= 1 && idx <= n) {
        setLevel(&devices[idx - 1], newLvl);
    }

    printf("Select device index to add hours (1 to %d) and hours: ", n);
    scanf("%d %f", &idx, &addHrs);
    if (idx >= 1 && idx <= n) {
        updateHours(&devices[idx - 1], addHrs);
    }

    int onCount = 0;
    float totalWatts = 0.0;
    float maxWatts = -1.0;
    Device *maxDevice = &devices[0];

    for (int i = 0; i < n; i++) {
        Device *ptr = &devices[i];
        if (ptr->isOn == 1) {
            onCount++;
        }
        float usage = calculatePowerUsage(ptr, ptr->hoursUsed);
        totalWatts += usage;
        if (usage > maxWatts) {
            maxWatts = usage;
            maxDevice = ptr;
        }
    }

    printf("\n--- Device Statuses ---\n");
    for (int i = 0; i < n; i++) {
        printDeviceStatus(&devices[i]);
    }

    printf("\nDevices ON: %d\n", onCount);
    printf("Highest Power Consuming Device: %s (%.2f Wh)\n", maxDevice->deviceName, maxWatts);
    printf("Total Power Consumption: %.2f Wh\n", totalWatts);

    Device *maxHrsDevice = &devices[0];
    for (int i = 1; i < n; i++) {
        Device *ptr = &devices[i];
        if (ptr->hoursUsed > maxHrsDevice->hoursUsed) {
            maxHrsDevice = ptr;
        }
    }
    printf("Most Used Device: %s (%.1f hrs)\n", maxHrsDevice->deviceName, maxHrsDevice->hoursUsed);
    if (maxHrsDevice->hoursUsed > 8.0) {
        printf("WARNING: %s exceeded 8 hours of usage!\n", maxHrsDevice->deviceName);
    }

    float cost = (totalWatts / 1000.0) * 15.0;
    printf("Total Daily Energy Cost: Rs. %.2f\n", cost);

    masterOff(devices, n);
    printf("\n--- After Master OFF ---\n");
    for (int i = 0; i < n; i++) {
        printDeviceStatus(&devices[i]);
    }

    return 0;
}