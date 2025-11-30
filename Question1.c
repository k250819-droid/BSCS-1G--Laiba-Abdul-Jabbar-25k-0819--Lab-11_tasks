#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100

typedef struct {
    int roll;
    char name[50];
    int marks[3];
    float percentage;
    char grade[3];
} Student;

void calculatePercentageAndGrade(Student *s) {
    int total = 0;
    for (int i = 0; i < 3; i++) {
        total += s->marks[i];
    }
    s->percentage = total / 3.0;

    if (s->percentage >= 90 && s->percentage <= 100) strcpy(s->grade, "A+");
    else if (s->percentage >= 80) strcpy(s->grade, "A");
    else if (s->percentage >= 70) strcpy(s->grade, "B+");
    else if (s->percentage >= 60) strcpy(s->grade, "B");
    else if (s->percentage >= 50) strcpy(s->grade, "C");
    else strcpy(s->grade, "F");
}

void inputStudent(Student *s) {
    printf("Enter roll number: ");
    scanf("%d", &s->roll);
    getchar(); 

    printf("Enter name: ");
    fgets(s->name, sizeof(s->name), stdin);
    s->name[strcspn(s->name, "\n")] = 0;

    for (int i = 0; i < 3; i++) {
        do {
            printf("Enter marks for subject %d (0-100): ", i + 1);
            scanf("%d", &s->marks[i]);
            if (s->marks[i] < 0 || s->marks[i] > 100)
                printf("Invalid marks! Try again.\n");
        } while (s->marks[i] < 0 || s->marks[i] > 100);
    }

    calculatePercentageAndGrade(s);
}

void displayStudent(Student s) {
    printf("Roll: %d, Name: %s, Marks: %d %d %d, Percentage: %.2f, Grade: %s\n",
           s.roll, s.name, s.marks[0], s.marks[1], s.marks[2], s.percentage, s.grade);
}

int searchByRoll(Student students[], int count, int roll) {
    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) return i;
    }
    return -1;
}

int searchByName(Student students[], int count, char name[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].name, name) == 0) return i;
    }
    return -1;
}

void displayByGrade(Student students[], int count, char grade[]) {
    printf("Students with grade %s:\n", grade);
    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].grade, grade) == 0)
            displayStudent(students[i]);
    }
}

float classAverage(Student students[], int count) {
    float total = 0;
    for (int i = 0; i < count; i++) {
        total += students[i].percentage;
    }
    return total / count;
}

void displayAboveAverage(Student students[], int count, float avg) {
    printf("Students above class average (%.2f):\n", avg);
    for (int i = 0; i < count; i++) {
        if (students[i].percentage > avg)
            displayStudent(students[i]);
    }
}

void displayBelowAverage(Student students[], int count, float avg) {
    printf("Students below class average (%.2f):\n", avg);
    for (int i = 0; i < count; i++) {
        if (students[i].percentage < avg)
            displayStudent(students[i]);
    }
}

void sortByPercentage(Student students[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (students[j].percentage > students[i].percentage) {
                Student temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
}

void displayAllWithRank(Student students[], int count) {
    sortByPercentage(students, count);
    printf("Ranked students:\n");
    for (int i = 0; i < count; i++) {
        printf("Rank %d: ", i + 1);
        displayStudent(students[i]);
    }
}

int main() {
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    do {
        printf("\nMenu:\n");
        printf("1. Add Student\n");
        printf("2. Search by Roll Number\n");
        printf("3. Search by Name\n");
        printf("4. Display Students by Grade\n");
        printf("5. Class Average and Above/Below Average\n");
        printf("6. Display All Students with Rank\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); 

        if (choice == 1) {
            inputStudent(&students[count]);
            count++;
        }
        else if (choice == 2) {
            int roll;
            printf("Enter roll number to search: ");
            scanf("%d", &roll);
            int idx = searchByRoll(students, count, roll);
            if (idx != -1) displayStudent(students[idx]);
            else printf("Student not found.\n");
        }
        else if (choice == 3) {
            char name[50];
            printf("Enter name to search: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0;
            int idx = searchByName(students, count, name);
            if (idx != -1) displayStudent(students[idx]);
            else printf("Student not found.\n");
        }
        else if (choice == 4) {
            char grade[3];
            printf("Enter grade to filter (A+, A, B+, B, C, F): ");
            scanf("%s", grade);
            displayByGrade(students, count, grade);
        }
        else if (choice == 5) {
            float avg = classAverage(students, count);
            printf("Class Average: %.2f\n", avg);
            displayAboveAverage(students, count, avg);
            displayBelowAverage(students, count, avg);
        }
        else if (choice == 6) {
            displayAllWithRank(students, count);
        }
        else if (choice == 7) {
            printf("Exiting...\n");
        }
        else {
            printf("Invalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}
