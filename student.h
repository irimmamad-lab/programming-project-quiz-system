#ifndef STUDENT_H
#define STUDENT_H

#define MAX_STUDENTS 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
    char surname[NAME_LENGTH];
} Student;

void addStudent(Student students[], int *count);

void displayStudents(Student students[], int count);

void saveStudentsToCSV(Student students[], int count);

void loadStudentsFromCSV(Student students[], int *count);

#endif