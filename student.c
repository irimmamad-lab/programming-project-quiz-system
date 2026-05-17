#include <stdio.h>
#include "../include/student.h"

void addStudent(Student students[], int *count) {

    if (*count >= MAX_STUDENTS) {
        printf("Student list is full.\n");
        return;
    }

    printf("Enter student ID: ");
    scanf("%d", &students[*count].id);

    printf("Enter student name: ");
    scanf("%s", students[*count].name);

    printf("Enter student surname: ");
    scanf("%s", students[*count].surname);

    (*count)++;

    printf("Student added successfully.\n");
}

void displayStudents(Student students[], int count) {

    int i;

    if (count == 0) {
        printf("No students available.\n");
        return;
    }

    for (i = 0; i < count; i++) {

        printf("\nStudent %d\n", i + 1);

        printf("ID: %d\n", students[i].id);

        printf("Name: %s\n", students[i].name);

        printf("Surname: %s\n", students[i].surname);
    }
}

void saveStudentsToCSV(Student students[], int count) {

    FILE *file;

    int i;

    file = fopen("data/students.csv", "w");

    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    for (i = 0; i < count; i++) {

        fprintf(file,
                "%d,%s,%s\n",
                students[i].id,
                students[i].name,
                students[i].surname);
    }

    fclose(file);

    printf("Students saved successfully.\n");
}

void loadStudentsFromCSV(Student students[], int *count) {

    FILE *file;

    file = fopen("data/students.csv", "r");

    if (file == NULL) {
        printf("File not found.\n");
        return;
    }

    *count = 0;

    while (fscanf(file,
                  "%d,%49[^,],%49[^\n]\n",
                  &students[*count].id,
                  students[*count].name,
                  students[*count].surname) == 3) {

        (*count)++;

        if (*count >= MAX_STUDENTS) {
            break;
        }
    }

    fclose(file);

    printf("Students loaded successfully.\n");
}