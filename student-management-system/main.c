#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define FILE_NAME "students.txt"

typedef struct {
    int id;
    char name[50];
    char className[20];
    float gpa;
} Student;

Student students[MAX_STUDENTS];
int studentCount = 0;

void readLine(const char *message, char *buffer, int size) {
    printf("%s", message);
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int readInt(const char *message) {
    char input[50];
    char *end;
    long value;

    while (1) {
        readLine(message, input, sizeof(input));
        value = strtol(input, &end, 10);
        if (end != input && *end == '\0') return (int)value;
        printf("Please enter a valid integer.\n");
    }
}

float readFloat(const char *message) {
    char input[50];
    char *end;
    float value;

    while (1) {
        readLine(message, input, sizeof(input));
        value = strtof(input, &end);
        if (end != input && *end == '\0' && value >= 0.0f && value <= 4.0f)
            return value;
        printf("GPA must be a number from 0.0 to 4.0.\n");
    }
}

void loadStudents(void) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) return;

    while (studentCount < MAX_STUDENTS &&
           fscanf(file, "%d|%49[^|]|%19[^|]|%f\n",
                  &students[studentCount].id,
                  students[studentCount].name,
                  students[studentCount].className,
                  &students[studentCount].gpa) == 4) {
        studentCount++;
    }
    fclose(file);
}

void saveStudents(void) {
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        printf("Could not save the data file.\n");
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        fprintf(file, "%d|%s|%s|%.2f\n",
                students[i].id, students[i].name,
                students[i].className, students[i].gpa);
    }
    fclose(file);
}

int findStudent(int id) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) return i;
    }
    return -1;
}

void addStudent(void) {
    if (studentCount >= MAX_STUDENTS) {
        printf("The student list is full.\n");
        return;
    }

    Student newStudent;
    newStudent.id = readInt("Student ID: ");
    if (findStudent(newStudent.id) != -1) {
        printf("This ID already exists.\n");
        return;
    }

    readLine("Full name: ", newStudent.name, sizeof(newStudent.name));
    readLine("Class: ", newStudent.className, sizeof(newStudent.className));
    newStudent.gpa = readFloat("GPA (0.0 - 4.0): ");

    if (strlen(newStudent.name) == 0 || strlen(newStudent.className) == 0) {
        printf("Name and class cannot be empty.\n");
        return;
    }

    students[studentCount++] = newStudent;
    saveStudents();
    printf("Student added successfully.\n");
}

void displayStudents(void) {
    if (studentCount == 0) {
        printf("No students found.\n");
        return;
    }

    printf("\n%-10s %-30s %-15s %-6s\n", "ID", "Full name", "Class", "GPA");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < studentCount; i++) {
        printf("%-10d %-30s %-15s %.2f\n",
               students[i].id, students[i].name,
               students[i].className, students[i].gpa);
    }
}

void searchStudent(void) {
    int id = readInt("Enter student ID to search: ");
    int index = findStudent(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("ID: %d\nName: %s\nClass: %s\nGPA: %.2f\n",
           students[index].id, students[index].name,
           students[index].className, students[index].gpa);
}

void updateStudent(void) {
    int id = readInt("Enter student ID to update: ");
    int index = findStudent(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    readLine("New full name: ", students[index].name, sizeof(students[index].name));
    readLine("New class: ", students[index].className, sizeof(students[index].className));
    students[index].gpa = readFloat("New GPA (0.0 - 4.0): ");
    saveStudents();
    printf("Student updated successfully.\n");
}

void deleteStudent(void) {
    int id = readInt("Enter student ID to delete: ");
    int index = findStudent(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    for (int i = index; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }
    studentCount--;
    saveStudents();
    printf("Student deleted successfully.\n");
}

int main(void) {
    int choice;
    loadStudents();

    do {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add student\n");
        printf("2. Display all students\n");
        printf("3. Search student by ID\n");
        printf("4. Update student\n");
        printf("5. Delete student\n");
        printf("0. Exit\n");

        choice = readInt("Choose an option: ");

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid option. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
