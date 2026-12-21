#include <stdio.h>
#define MAX_STUDENTS 50
#define MAX_DAYS 100

void showReport(char names[][40], int attendance[][MAX_DAYS], int present[],
                int n, int days) {
    if (n == 0 || days == 0) { puts("No attendance data available."); return; }
    printf("\n%-25s %-12s %-12s %s\n", "Student", "Present", "Percentage", "Status");
    for (int i = 0; i < n; i++) {
        float pct = (float)present[i] / days * 100;
        printf("%-25s %-12d %-11.2f%% %s\n", names[i], present[i], pct,
               pct < 75 ? "Below 75%" : "Eligible");
    }
}
int main(void) {
    char names[MAX_STUDENTS][40];
    int attendance[MAX_STUDENTS][MAX_DAYS] = {{0}};
    int present[MAX_STUDENTS] = {0}, n, days, value, i, j, choice;
    printf("Number of students (1-%d): ", MAX_STUDENTS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_STUDENTS) return 1;
    printf("Number of class days (1-%d): ", MAX_DAYS);
    if (scanf("%d", &days) != 1 || days < 1 || days > MAX_DAYS) return 1;
    for (i = 0; i < n; i++) {
        printf("Student %d name: ", i + 1);
        scanf(" %39[^\n]", names[i]);
        printf("Enter attendance for %d days (1=Present, 0=Absent):\n", days);
        for (j = 0; j < days; j++) {
            do {
                printf("Day %d: ", j + 1);
                if (scanf("%d", &value) != 1) return 1;
                if (value != 0 && value != 1) puts("Enter only 0 or 1.");
            } while (value != 0 && value != 1);
            attendance[i][j] = value;
            present[i] += value;
        }
    }
    do {
        printf("\n===== ATTENDANCE ANALYZER =====\n1. View attendance report\n2. Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) showReport(names, attendance, present, n, days);
        else if (choice != 2) puts("Invalid choice.");
    } while (choice != 2);
    return 0;
}
