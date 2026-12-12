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

// Task 2: Check length (6-12) and that every character is alphanumeric
int isValidRoll(const char *roll) {
    int len = strlen(roll);
    if (len < 6 || len > 12) {
        return 0;
    }
    for (int i = 0; roll[i] != '\0'; i++) {
        if (!isalnum((unsigned char)roll[i])) {
            return 0;
        }
    }
    return 1;
}

// Helper for Tasks 6, 7, 8: Case-insensitive string comparison
int equalsIgnoreCase(const char *s1, const char *s2) {
    int i = 0;
    while (s1[i] != '\0' || s2[i] != '\0') {
        if (tolower((unsigned char)s1[i]) != tolower((unsigned char)s2[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Task 6: Check if roll number already exists (ignoring upper/lower case)
int isDuplicateRoll(Seat *seats, int count, const char *roll) {
    for (int i = 0; i < count; i++) {
        if (equalsIgnoreCase(seats[i].rollNumber, roll)) {
            return 1;
        }
    }
    return 0;
}

// Helper to input validated & unique student details at index 'idx'
void inputStudent(Seat *seats, int idx) {
    char tempRoll[50];
    char tempName[100];

    // Validate roll number (Task 2 & Task 6)
    while (1) {
        printf("Enter roll number (6-12 alphanumeric chars): ");
        scanf(" %49s", tempRoll);

        if (!isValidRoll(tempRoll)) {
            printf("Invalid roll number! Must be 6-12 alphanumeric characters.\n");
        } else if (isDuplicateRoll(seats, idx, tempRoll)) {
            printf("Duplicate roll number! This roll number is already registered.\n");
        } else {
            // Store roll number in uppercase for clean sorting & display
            for (int j = 0; tempRoll[j] != '\0'; j++) {
                tempRoll[j] = toupper((unsigned char)tempRoll[j]);
            }
            strcpy(seats[idx].rollNumber, tempRoll);
            break;
        }
    }

    // Clear leftover newline before fgets()
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    // Input and dynamically allocate exact memory for studentName (Task 3)
    printf("Enter student name: ");
    fgets(tempName, sizeof(tempName), stdin);
    tempName[strcspn(tempName, "\n")] = '\0';

    seats[idx].studentName = (char *)malloc((strlen(tempName) + 1) * sizeof(char));
    if (seats[idx].studentName == NULL) {
        printf("Memory allocation failed for student name!\n");
        exit(1);
    }
    strcpy(seats[idx].studentName, tempName);
}

// Task 9: Sort seating plan alphabetically by roll number before assigning seats
void sortByRollNumber(Seat *seats, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (strcmp(seats[j].rollNumber, seats[j + 1].rollNumber) > 0) {
                Seat temp = seats[j];
                seats[j] = seats[j + 1];
                seats[j + 1] = temp;
            }
        }
    }
}

// Task 4: Generate seat numbers in format H<hall>-S<seat> based on hall capacity
void assignSeats(Seat *seats, int n, int capacity) {
    sortByRollNumber(seats, n); // Ensure sorted before assigning seats (Task 9)
    for (int i = 0; i < n; i++) {
        int hall = (i / capacity) + 1;
        int seat = (i % capacity) + 1;
        seats[i].hallNumber = hall;
        sprintf(seats[i].seatNumber, "H%d-S%02d", hall, seat);
    }
}

// Task 8: Search for a student by roll number and display their seat
void searchStudent(Seat *seats, int n) {
    if (n == 0) {
        printf("No students registered.\n");
        return;
    }
    char target[50];
    printf("Enter roll number to search: ");
    scanf(" %49s", target);

    for (int i = 0; i < n; i++) {
        if (equalsIgnoreCase(seats[i].rollNumber, target)) {
            printf("\n--- Student Found ---\n");
            printf("Name        : %s\n", seats[i].studentName);
            printf("Roll Number : %s\n", seats[i].rollNumber);
            printf("Hall Number : %d\n", seats[i].hallNumber);
            printf("Seat Number : %s\n", seats[i].seatNumber);
            return;
        }
    }
    printf("Student with roll number '%s' not found.\n", target);
}

// Task 10: Display the final seating plan grouped by hall
void displaySeatingPlan(Seat *seats, int n, int capacity) {
    if (n == 0) {
        printf("\nSeating plan is currently empty.\n");
        return;
    }
    int totalHalls = (n + capacity - 1) / capacity;

    printf("\n========================================\n");
    printf("        FINAL EXAM SEATING PLAN         \n");
    printf("========================================\n");

    for (int h = 1; h <= totalHalls; h++) {
        printf("\n--- Hall %d ---\n", h);
        printf("%-10s | %-15s | %s\n", "Seat", "Roll Number", "Student Name");
        printf("----------------------------------------\n");
        for (int i = 0; i < n; i++) {
            if (seats[i].hallNumber == h) {
                printf("%-10s | %-15s | %s\n",
                       seats[i].seatNumber,
                       seats[i].rollNumber,
                       seats[i].studentName);
            }
        }
    }
    printf("========================================\n");
}

int main() {
    int n, capacity;

    printf("Enter hall capacity (seats per hall): ");
    scanf("%d", &capacity);
    while (capacity <= 0) {
        printf("Capacity must be greater than 0. Enter again: ");
        scanf("%d", &capacity);
    }

    printf("Enter initial number of students: ");
    scanf("%d", &n);
    while (n <= 0) {
        printf("Initial count must be at least 1. Enter again: ");
        scanf("%d", &n);
    }

    // Task 1: Dynamically allocate array of Seat structures using malloc()
    Seat *seats = (Seat *)malloc(n * sizeof(Seat));
    if (seats == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Input initial students
    for (int i = 0; i < n; i++) {
        printf("\n--- Student %d ---\n", i + 1);
        inputStudent(seats, i);
    }

    // Sort and assign initial seats (Tasks 4 & 9)
    assignSeats(seats, n, capacity);

    int choice;
    do {
        printf("\n========= EXAM SEATING MENU =========\n");
        printf("1. Add additional students (realloc)\n");
        printf("2. Remove a student\n");
        printf("3. Search student by roll number\n");
        printf("4. Display seating plan (grouped by hall)\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            // Task 5: Use realloc() to make room for additional students
            int addCount;
            printf("How many additional students to add? ");
            scanf("%d", &addCount);

            if (addCount > 0) {
                Seat *temp = (Seat *)realloc(seats, (n + addCount) * sizeof(Seat));
                if (temp == NULL) {
                    printf("Reallocation failed! Keeping existing list.\n");
                } else {
                    seats = temp;
                    for (int i = n; i < n + addCount; i++) {
                        printf("\n--- New Student %d ---\n", i + 1);
                        inputStudent(seats, i);
                    }
                    n += addCount;
                    assignSeats(seats, n, capacity); // Re-sort & re-assign seats
                    printf("Added %d student(s) and updated seating plan.\n", addCount);
                }
            }
        } else if (choice == 2) {
            // Task 7: Remove student, free name, shift left, shrink with realloc, re-generate seats
            if (n == 0) {
                printf("No students to remove.\n");
                continue;
            }
            char delRoll[50];
            printf("Enter roll number to remove: ");
            scanf(" %49s", delRoll);

            int foundIdx = -1;
            for (int i = 0; i < n; i++) {
                if (equalsIgnoreCase(seats[i].rollNumber, delRoll)) {
                    foundIdx = i;
                    break;
                }
            }

            if (foundIdx == -1) {
                printf("Student with roll number '%s' not found.\n", delRoll);
            } else {
                // 1. Free studentName
                free(seats[foundIdx].studentName);

                // 2. Shift remaining records left
                for (int i = foundIdx; i < n - 1; i++) {
                    seats[i] = seats[i + 1];
                }
                n--;

                // 3. Shrink array with realloc()
                if (n > 0) {
                    Seat *temp = (Seat *)realloc(seats, n * sizeof(Seat));
                    if (temp != NULL) {
                        seats = temp;
                    }
                    // 4. Re-generate seat numbers
                    assignSeats(seats, n, capacity);
                } else {
                    free(seats);
                    seats = NULL;
                }
                printf("Student removed and seat numbers re-generated.\n");
            }
        } else if (choice == 3) {
            searchStudent(seats, n);
        } else if (choice == 4) {
            displaySeatingPlan(seats, n, capacity);
        } else if (choice != 5) {
            printf("Invalid choice! Try again.\n");
        }
    } while (choice != 5);

    // Task 10 & 11: Display final seating plan before exiting, then free all memory
    displaySeatingPlan(seats, n, capacity);

    for (int i = 0; i < n; i++) {
        free(seats[i].studentName);
    }
    free(seats);

    printf("\nMemory freed successfully. Exiting program.\n");
    return 0;
}