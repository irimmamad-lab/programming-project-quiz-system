#include <stdio.h>
#include <string.h>
#define MAX_STUDENTS 100

struct Student {
    int id;
    char name[50];
    char surname[50];
};
struct Question {
    int id;
    int type;
    char text[200];
    char optionA[100];
    char optionB[100];
    char optionC[100];
    char optionD[100];
    char correctAnswer[100];
};

void writeLog(char message[]) {

    FILE *file;

    file = fopen("log.txt", "a");

    if (file == NULL) {
        return;
    }

    fprintf(file, "%s\n", message);

    fclose(file);
}

void addStudent(struct Student students[], int *count) {

    printf("Enter student ID: ");
    scanf("%d", &students[*count].id);

    printf("Enter student name: ");
    scanf("%s", students[*count].name);

    printf("Enter student surname: ");
    scanf("%s", students[*count].surname);

    (*count)++;

    printf("Student added successfully.\n");

    writeLog("Student added");
}

void displayStudents(struct Student students[], int count) {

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

void saveStudents(struct Student students[], int count) {

    FILE *file;

    int i;

    file = fopen("students.csv", "w");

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

void loadStudents(struct Student students[], int *count) {

    FILE *file;

    file = fopen("students.csv", "r");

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
    }

    fclose(file);

    printf("Students loaded successfully.\n");

    writeLog("Question added");
}
void addQuestion(struct Question questions[], int *count) {

    printf("Enter question ID: ");
    scanf("%d", &questions[*count].id);

    printf("Enter question type (1 = multiple choice, 2 = open answer): ");
    scanf("%d", &questions[*count].type);

    printf("Enter question text: ");
    scanf(" %[^\n]", questions[*count].text);

    if (questions[*count].type == 1) {

        printf("Enter option A: ");
        scanf(" %[^\n]", questions[*count].optionA);

        printf("Enter option B: ");
        scanf(" %[^\n]", questions[*count].optionB);

        printf("Enter option C: ");
        scanf(" %[^\n]", questions[*count].optionC);

        printf("Enter option D: ");
        scanf(" %[^\n]", questions[*count].optionD);
    }

    printf("Enter correct answer: ");
    scanf(" %[^\n]", questions[*count].correctAnswer);

    (*count)++;

    printf("Question added successfully.\n");
}
void displayQuestions(struct Question questions[], int count) {

    int i;

    if (count == 0) {
        printf("No questions available.\n");
        return;
    }

    for (i = 0; i < count; i++) {

        printf("\nQuestion %d\n", i + 1);
        printf("ID: %d\n", questions[i].id);
        printf("Type: %d\n", questions[i].type);
        printf("Text: %s\n", questions[i].text);

        if (questions[i].type == 1) {
            printf("A: %s\n", questions[i].optionA);
            printf("B: %s\n", questions[i].optionB);
            printf("C: %s\n", questions[i].optionC);
            printf("D: %s\n", questions[i].optionD);
        }

        printf("Correct answer: %s\n", questions[i].correctAnswer);
    }
}

void saveQuestions(struct Question questions[], int count) {

    FILE *file;
    int i;

    file = fopen("questions.csv", "w");

    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    for (i = 0; i < count; i++) {

        fprintf(file, "%d,%d,%s,%s,%s,%s,%s,%s\n",
                questions[i].id,
                questions[i].type,
                questions[i].text,
                questions[i].optionA,
                questions[i].optionB,
                questions[i].optionC,
                questions[i].optionD,
                questions[i].correctAnswer);
    }

    fclose(file);

    printf("Questions saved successfully.\n");
}

void loadQuestions(struct Question questions[], int *count) {

    FILE *file;

    file = fopen("questions.csv", "r");

    if (file == NULL) {
        printf("File not found.\n");
        return;
    }

    *count = 0;

    while (fscanf(file,
                  "%d,%d,%199[^,],%99[^,],%99[^,],%99[^,],%99[^,],%99[^\n]\n",
                  &questions[*count].id,
                  &questions[*count].type,
                  questions[*count].text,
                  questions[*count].optionA,
                  questions[*count].optionB,
                  questions[*count].optionC,
                  questions[*count].optionD,
                  questions[*count].correctAnswer) == 8) {

        (*count)++;
    }

    fclose(file);

    printf("Questions loaded successfully.\n");
}
 
void saveResult(int score, int total) {

    FILE *file;

    file = fopen("results.txt", "a");

    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    fprintf(file, "Score: %d/%d\n", score, total);

    fclose(file);
}

 void startTest(struct Question questions[], int count) {

    int i;
    char answer[100];
    int score = 0;

    if (count == 0) {
        printf("No questions available.\n");
        return;
    }

    for (i = 0; i < count; i++) {

        printf("\nQuestion %d\n", i + 1);
        printf("%s\n", questions[i].text);

        if (questions[i].type == 1) {
            printf("A. %s\n", questions[i].optionA);
            printf("B. %s\n", questions[i].optionB);
            printf("C. %s\n", questions[i].optionC);
            printf("D. %s\n", questions[i].optionD);
        }

        printf("Your answer: ");
        scanf("%s", answer);

        if (strcmp(answer, questions[i].correctAnswer) == 0) {
            score++;
        }
    }

    printf("\nFinal score: %d/%d\n", score, count);

    saveResult(score, count);
}


int main() {

    struct Student students[MAX_STUDENTS];
    struct Question questions[100];

    int count = 0;
    int questionCount = 0;

    int choice;

    do {

        printf("\n===== QUIZ SYSTEM =====\n");

        printf("1. Add Student\n");

        printf("2. Display Students\n");

        printf("3. Save Students\n");

        printf("4. Load Students\n");

        printf("5. Add Question\n");

        printf("6. Display Questions\n");

        printf("7. Save Questions\n");

        printf("8. Load Questions\n");

        printf("9. Start Test\n");

        printf("0. Exit\n");

        printf("Enter your choice: ");

        scanf("%d", &choice);

        switch(choice) {

            case 1:

                addStudent(students, &count);

                break;

            case 2:

                displayStudents(students, count);

                break;

            case 3:

                saveStudents(students, count);

                break;

            case 4:

                loadStudents(students, &count);

                break;

                case 5:

                addQuestion(questions, &questionCount);
                break;

            case 6:

                displayQuestions(questions, questionCount);
                break;


            case 7:

                saveQuestions(questions, questionCount);
                break;

            case 8:

                loadQuestions(questions, &questionCount); 
                break;

            case 9:

                startTest(questions, questionCount);
                break;

            case 0:

                printf("Exiting program.\n");

                break;

            default:

                printf("Invalid choice.\n");
        }

    } while(choice != 0);

    return 0;
}