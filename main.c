#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100

typedef struct {
    int id;
    char name[100];
    float grade;
} Student;

Student students[MAX_STUDENTS];
int count = 0;

void loadStudents(void) {
    FILE *file = fopen("students.txt", "r");
    if (file == NULL) return;

    while (count < MAX_STUDENTS &&
           fscanf(file, "%d|%99[^|]|%f\n",
                  &students[count].id,
                  students[count].name,
                  &students[count].grade) == 3) {
        count++;
    }

    fclose(file);
}

void saveStudents(void) {
    FILE *file = fopen("students.txt", "w");
    if (file == NULL) {
        printf("File could not be saved.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%d|%s|%.2f\n",
                students[i].id,
                students[i].name,
                students[i].grade);
    }

    fclose(file);
}

void addStudent(void) {
    if (count >= MAX_STUDENTS) {
        printf("Student limit reached.\n");
        return;
    }

    Student s;

    printf("Student ID: ");
    if (scanf("%d", &s.id) != 1) {
        printf("Invalid ID.\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < count; i++) {
        if (students[i].id == s.id) {
            printf("This ID already exists.\n");
            while (getchar() != '\n');
            return;
        }
    }

    while (getchar() != '\n');

    printf("Student name: ");
    if (fgets(s.name, sizeof(s.name), stdin) == NULL) return;
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Grade: ");
    if (scanf("%f", &s.grade) != 1 || s.grade < 0 || s.grade > 100) {
        printf("Invalid grade. Enter a value between 0 and 100.\n");
        while (getchar() != '\n');
        return;
    }

    while (getchar() != '\n');

    students[count++] = s;
    saveStudents();

    printf("Student added successfully.\n");
}

void listStudents(void) {
    if (count == 0) {
        printf("No students found.\n");
        return;
    }

    printf("\nID\tName\t\tGrade\n");
    printf("--------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%d\t%-16s %.2f\n",
               students[i].id,
               students[i].name,
               students[i].grade);
    }
}

void searchStudent(void) {
    int id;
    printf("Enter student ID: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID.\n");
        while (getchar() != '\n');
        return;
    }

    while (getchar() != '\n');

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            printf("ID: %d\nName: %s\nGrade: %.2f\n",
                   students[i].id,
                   students[i].name,
                   students[i].grade);
            return;
        }
    }

    printf("Student not found.\n");
}

void deleteStudent(void) {
    int id;
    printf("Enter student ID to delete: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID.\n");
        while (getchar() != '\n');
        return;
    }

    while (getchar() != '\n');

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            for (int j = i; j < count - 1; j++) {
                students[j] = students[j + 1];
            }

            count--;
            saveStudents();
            printf("Student deleted successfully.\n");
            return;
        }
    }

    printf("Student not found.\n");
}

void showAverage(void) {
    if (count == 0) {
        printf("No grades available.\n");
        return;
    }

    float total = 0;

    for (int i = 0; i < count; i++) {
        total += students[i].grade;
    }

    printf("Class average: %.2f\n", total / count);
}

int main(void) {
    int choice;
    loadStudents();

    do {
        printf("\n=== STUDENT MANAGEMENT SYSTEM ===\n");
        printf("1. Add student\n");
        printf("2. List students\n");
        printf("3. Search student\n");
        printf("4. Delete student\n");
        printf("5. Show class average\n");
        printf("0. Exit\n");
        printf("Your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice.\n");
            while (getchar() != '\n');
            continue;
        }

        while (getchar() != '\n');

        switch (choice) {
            case 1: addStudent(); break;
            case 2: listStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: showAverage(); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice.\n");
        }

    } while (choice != 0);

    return 0;
}
