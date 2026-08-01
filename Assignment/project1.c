Mini Project 1: “Student Productivity Tracker” Objective: Combine loops, arrays, and file handling to build a console-based app that logs daily study hours and generates a weekly progress report. Trainer Coverage: Guide students to design menu-driven interface. Discuss file I/O for persistence.
Answer:
#include <stdio.h>
#include <stdlib.h>

#define DAYS 7

void logMinutes(int minutes[]) {
    FILE *file = fopen("music_log.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    printf("\nEnter music listening time in minutes for each day of the week:\n");
    for (int i = 0; i < DAYS; i++) {
        printf("Day %d: ", i + 1);
        scanf("%d", &minutes[i]);
        fprintf(file, "%d\n", minutes[i]);
    }

    fclose(file);
    printf("Data successfully logged and saved to music_log.txt!\n");
}

void viewSummaryAndReport(int minutes[]) {
    FILE *file = fopen("music_log.txt", "r");
    if (file == NULL) {
        printf("No saved data found in music_log.txt.\n");
        return;
    }

    int total = 0;
    int highest = -1;
    int count = 0;

    printf("\n--- Weekly Listening Log ---\n");
    for (int i = 0; i < DAYS; i++) {
        if (fscanf(file, "%d", &minutes[i]) == 1) {
            printf("Day %d: %d mins\n", i + 1, minutes[i]);
            total += minutes[i];
            if (minutes[i] > highest) {
                highest = minutes[i];
            }
            count++;
        }
    }
    fclose(file);

    if (count == 0) {
        printf("The log file is empty.\n");
        return;
    }

    double average = (double)total / count;

    printf("\n--- Weekly Report ---\n");
    printf("Total Listening Time: %d mins\n", total);
    printf("Average Daily Listening Time: %.2f mins\n", average);
    printf("Highest Listening Time in a Day: %d mins\n", highest);
}

void resetData(int minutes[]) {
    char confirm;
    printf("\nAre you sure you want to reset all data? (y/n): ");
    scanf(" %c", &confirm);

    if (confirm == 'y' || confirm == 'Y') {
        for (int i = 0; i < DAYS; i++) {
            minutes[i] = 0;
        }

        FILE *file = fopen("music_log.txt", "w");
        if (file != NULL) {
            fclose(file);
        }

        printf("All weekly data has been reset successfully.\n");
    } else {
        printf("Reset operation cancelled.\n");
    }
}

int main() {
    int minutes[DAYS] = {0};
    int choice;

    do {
        printf("\n=== Music Listening Logger ===\n");
        printf("1. Log Daily Listening Minutes\n");
        printf("2. View Weekly Summary and Report\n");
        printf("3. Reset Weekly Data\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                logMinutes(minutes);
                break;
            case 2:
                viewSummaryAndReport(minutes);
                break;
            case 3:
                resetData(minutes);
                break;
            case 4:
                printf("Exiting Music Listening Logger. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please enter a valid menu option.\n");
        }
    } while (choice != 4);

    return 0;
}