#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define FILENAME "students.csv"

// Structure for a student record
typedef struct {
    int rollNumber;
    char name[50];
    char course[50];
    float grade;
} Student;

// Global array and counters
Student students[MAX_STUDENTS];
int studentCount = 0;
int nextRollNumber = 1;

// Function Prototypes
void addStudent();
void viewStudents();
void searchStudent();
void deleteStudent();
void saveStudentsToFile();
void loadStudentsFromFile();
void clearInputBuffer();

int main() {
    int choice;
    loadStudentsFromFile(); // Load data on startup

    while (1) {
        printf("\n--- Student Record System ---\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search for a Student\n");
        printf("4. Delete a Student\n");
        printf("5. Save and Exit\n");
        printf("-----------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5:
                saveStudentsToFile();
                printf("Student records saved. Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("Maximum student capacity reached.\n");
        return;
    }
    Student *s = &students[studentCount];
    s->rollNumber = nextRollNumber++;

    printf("Enter student name: ");
    fgets(s->name, 50, stdin);
    s->name[strcspn(s->name, "\n")] = 0;

    printf("Enter course: ");
    fgets(s->course, 50, stdin);
    s->course[strcspn(s->course, "\n")] = 0;

    printf("Enter grade (e.g., 85.5): ");
    scanf("%f", &s->grade);
    clearInputBuffer();

    studentCount++;
    printf("Student added successfully with Roll Number: %d\n", s->rollNumber);
}

void viewStudents() {
    if (studentCount == 0) {
        printf("\nNo student records found.\n");
        return;
    }
    printf("\n--- All Student Records ---\n");
    printf("%-10s %-20s %-20s %-10s\n", "Roll No.", "Name", "Course", "Grade");
    printf("----------------------------------------------------------------\n");
    for (int i = 0; i < studentCount; i++) {
        printf("%-10d %-20s %-20s %-10.2f\n",
               students[i].rollNumber, students[i].name, students[i].course, students[i].grade);
    }
    printf("----------------------------------------------------------------\n");
}

void searchStudent() {
    int roll;
    printf("Enter Roll Number to search: ");
    scanf("%d", &roll);
    clearInputBuffer();

    for (int i = 0; i < studentCount; i++) {
        if (students[i].rollNumber == roll) {
            printf("\n--- Student Found ---\n");
            printf("Roll Number: %d\n", students[i].rollNumber);
            printf("Name:        %s\n", students[i].name);
            printf("Course:      %s\n", students[i].course);
            printf("Grade:       %.2f\n", students[i].grade);
            printf("-----------------------\n");
            return;
        }
    }
    printf("No student found with Roll Number %d.\n", roll);
}

void deleteStudent() {
    int roll, index = -1;
    printf("Enter Roll Number to delete: ");
    scanf("%d", &roll);
    clearInputBuffer();

    for (int i = 0; i < studentCount; i++) {
        if (students[i].rollNumber == roll) {
            index = i;
            break;
        }
    }

    if (index != -1) {
        // Shift all elements after this index to the left
        for (int i = index; i < studentCount - 1; i++) {
            students[i] = students[i + 1];
        }
        studentCount--;
        printf("Student with Roll Number %d deleted successfully.\n", roll);
    } else {
        printf("No student found with Roll Number %d.\n", roll);
    }
}

void saveStudentsToFile() {
    FILE *file = fopen(FILENAME, "w");
    if (!file) {
        printf("Error: Could not save data.\n");
        return;
    }
    for (int i = 0; i < studentCount; i++) {
        fprintf(file, "%d,\"%s\",\"%s\",%.2f\n",
                students[i].rollNumber, students[i].name, students[i].course, students[i].grade);
    }
    fclose(file);
}

void loadStudentsFromFile() {
    FILE *file = fopen(FILENAME, "r");
    if (!file) return; // File doesn't exist yet

    while (studentCount < MAX_STUDENTS &&
           fscanf(file, "%d,\"%49[^\"]\",\"%49[^\"]\",%f\n",
                  &students[studentCount].rollNumber, students[studentCount].name,
                  students[studentCount].course, &students[studentCount].grade) == 4) {
        if (students[studentCount].rollNumber >= nextRollNumber) {
            nextRollNumber = students[studentCount].rollNumber + 1;
        }
        studentCount++;
    }
    fclose(file);
}