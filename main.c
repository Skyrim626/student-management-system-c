#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    char course[50];
    float grade;
};

// Functions declarations
void addStudent(struct Student students[], int *count);
void displayStudents(struct Student students[], int count);
void searchStudent(struct Student students[], int count);
void updateStudent(struct Student students[], int count);
void saveToFile(struct Student students[], int count);
void loadFromFile(struct Student students[], int *count);

int main() {

    struct Student students[100];
    int count = 0;
    int choice;

    loadFromFile(students, &count);

    do {

        printf("\n==============================\n");
        printf("   STUDENT MANAGEMENT SYSTEM");
        printf("\n==============================\n");

        printf("1. Add Student Record\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student Grade\n");
        printf("5. Save and Exit\n");
        printf("==============================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {

            case 1:
                addStudent(students, &count);
                break;
            case 2:
                displayStudents(students, count);
                break;
            case 3:
                searchStudent(students, count);
                break;
            case 4:
                updateStudent(students, count);
                break;

            case 5:
                saveToFile(students, count);
                printf("\nAll records saved. Exiting program....\n");
                break;

            default:
                printf("\nInvalid choice. Try again\n");
        }

    } while(choice!=5);


    return 0;
}

void addStudent(struct Student students[], int *count) {

    struct Student s;
    printf("\nEnter student ID: ");
    scanf("%d", &s.id);
    getchar();

    for (int i = 0; i < *count; i++) {
        if(students[i].id == s.id) {
            printf("Student ID already exists!\n");
            return;
        }
    }

    printf("Enter Student name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Enter Course: ");
    fgets(s.course, sizeof(s.course), stdin);
    s.course[strcspn(s.course, "\n")] = '\0';

    printf("Enter Grade: ");
    scanf("%f", &s.grade);

    students[*count] = s;

    (*count) ++ ;

    printf("\nStudent recorded added successfully!\n");
}

// Function to display all students
void displayStudents(struct Student students[], int count) {
    if(count == 0) {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n%-5s %-20s %-20s %-10s\n", "ID", "NAME", "COURSE", "GRADE");

    printf("------------------------------------------------------------------\n");

    for(int i = 0; i < count; i++) {
        printf("%-5d %-20s %-20s %-10.2f\n", students[i].id, students[i].name, students[i].course, students[i].grade);
    }
}


// Function to search for a student by ID
void searchStudent(struct Student students[], int count) {

    int id;
    int found = 0;

    printf("\nEnter Student ID to search: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++) {

        if(students[i].id == id) {
            printf("\nStudent Found:\n");
            printf("ID: %d\nName: %s\nCourse: %s\nGrade: %.2f\n", students[i].id, students[i].name, students[i].course, students[i].grade);
            found = 1;
            break;
        }

    }

    if(!found) {
        printf("No student found with ID %d.\n", id);
    }
}

// Function to update student's grade
void updateStudent(struct Student students[], int count) {

    int id;
    float newGrade;
    int found = 0;

    printf("\nEnter Student ID to update grade: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i ++) {

        if(students[i].id == id) {
            printf("Enter new grade for %s: ", students[i].name);
            scanf("%f", &newGrade);

            students[i].grade = newGrade;
            printf("Grade updated successfully!\n");
            found = 1;

            break;
        }

    }

    if(!found) {
        printf("Student with ID %d not found\n", id);
    }
}


// Function to save records to file
void saveToFile(struct Student students[], int count) {

    FILE *fp = fopen("students.txt", "w");

    if (fp == NULL) {
        printf("Error saving file.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp,"%d|%s|%s|%.2f\n", students[i].id, students[i].name, students[i].course, students[i].grade);
    }

    fclose(fp);
}

// Function to load records from file
void loadFromFile(struct Student students[], int *count) {

    FILE *fp = fopen("students.txt", "r");

    if(fp == NULL) {
        // no file yer
        *count = 0;
        return;
    }

    struct Student s;

    while(fscanf(fp, "%d|%49[^|]|%49[^|]|%f\n", &s.id, s.name, s.course, &s.grade) == 4) {
        students[*count] = s;

        (*count)++;
    }

    fclose(fp);
}
