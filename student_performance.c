/* Student Performance Analysis and Management System
   Simple C mini project */

#include <stdio.h>
#include <string.h>

#define MAX 50      /* maximum students */
#define SUB 3       /* number of subjects */

extern int passMark;            /* extern: shared pass mark, defined below */

/* union: a student gives either Aadhaar or college ID */
union Id {
    char aadhaar[13];
    char collegeId[15];
};

/* structure for one student */
struct Student {
    int regNo;
    char name[30];
    char dept[20];
    int marks[SUB];             /* array of marks */
    int idType;                 /* 1 = Aadhaar, 2 = College ID */
    union Id id;
    int total;
    float avg;
    char grade;
};

static int count = 0;           /* static: number of students */
int passMark = 40;

void addStudent(struct Student *s);
void calculateGrade(struct Student *s);
void displayResult(struct Student *s);
void findTopper(struct Student *s, int n);

int main() {
    struct Student students[MAX];
    int choice;
    register int i;             /* register: loop counter */
    FILE *fp;

    do {
        printf("\n--- STUDENT PERFORMANCE SYSTEM ---\n");
        printf("1. Add student\n2. Show all results\n3. Find topper\n");
        printf("4. Save to file\n5. Load from file\n0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (count < MAX) {
                    addStudent(&students[count]);
                    calculateGrade(&students[count]);
                    count++;
                } else
                    printf("Class is full!\n");
                break;
            case 2:
                for (i = 0; i < count; i++)
                    displayResult(&students[i]);
                break;
            case 3:
                findTopper(students, count);
                break;
            case 4:
                fp = fopen("students.dat", "wb");
                if (fp == NULL) {
                    printf("File error!\n");
                } else {
                    fwrite(&count, sizeof(int), 1, fp);
                    fwrite(students, sizeof(struct Student), count, fp);
                    fclose(fp);
                    printf("Records saved.\n");
                }
                break;
            case 5:
                fp = fopen("students.dat", "rb");
                if (fp == NULL) {
                    printf("No saved file found.\n");
                } else {
                    fread(&count, sizeof(int), 1, fp);
                    fread(students, sizeof(struct Student), count, fp);
                    fclose(fp);
                    printf("%d record(s) loaded.\n", count);
                }
                break;
            case 0:
                printf("Bye!\n");
                break;
            default:
                printf("Wrong choice!\n");
        }
    } while (choice != 0);

    return 0;
}

/* read details of one student using a pointer */
void addStudent(struct Student *s) {
    register int i;

    printf("Register number: ");
    scanf("%d", &s->regNo);
    printf("Name: ");
    scanf(" %[^\n]", s->name);
    printf("Department: ");
    scanf(" %[^\n]", s->dept);

    for (i = 0; i < SUB; i++) {
        printf("Marks in subject %d: ", i + 1);
        scanf("%d", &s->marks[i]);
    }

    printf("ID type (1 = Aadhaar, 2 = College ID): ");
    scanf("%d", &s->idType);
    if (s->idType == 1) {
        printf("Aadhaar number: ");
        scanf("%12s", s->id.aadhaar);
    } else {
        s->idType = 2;
        printf("College ID: ");
        scanf("%14s", s->id.collegeId);
    }
}

/* find total, average and grade */
void calculateGrade(struct Student *s) {
    auto int sum = 0;           /* auto: normal local variable */
    register int i;

    for (i = 0; i < SUB; i++)
        sum += s->marks[i];

    s->total = sum;
    s->avg = (float)sum / SUB;

    if (s->avg >= 90)
        s->grade = 'A';
    else if (s->avg >= 75)
        s->grade = 'B';
    else if (s->avg >= 60)
        s->grade = 'C';
    else if (s->avg >= passMark)
        s->grade = 'D';
    else
        s->grade = 'F';
}

/* print result of one student */
void displayResult(struct Student *s) {
    register int i;

    printf("\nReg No : %d\n", s->regNo);
    printf("Name   : %s\n", s->name);
    printf("Dept   : %s\n", s->dept);
    if (s->idType == 1)
        printf("Aadhaar: %s\n", s->id.aadhaar);
    else
        printf("College ID: %s\n", s->id.collegeId);

    for (i = 0; i < SUB; i++)
        printf("Subject %d: %d\n", i + 1, s->marks[i]);

    printf("Total  : %d\n", s->total);
    printf("Average: %.2f\n", s->avg);
    printf("Grade  : %c\n", s->grade);
    printf("Result : %s\n", s->grade == 'F' ? "FAIL" : "PASS");
}

/* find the student with the highest total */
void findTopper(struct Student *s, int n) {
    register int i;
    int top = 0;

    if (n == 0) {
        printf("No students yet.\n");
        return;
    }

    for (i = 1; i < n; i++) {
        if (s[i].total > s[top].total)
            top = i;
    }

    printf("\n*** CLASS TOPPER ***");
    displayResult(&s[top]);
}
