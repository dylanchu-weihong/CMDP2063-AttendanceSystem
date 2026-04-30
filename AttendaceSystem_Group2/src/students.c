#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "students.h"

int isValidEmail(const char* email) {
    return strchr(email, '@') != NULL;
}

int isDuplicateID(Student* students, int count, const char* id) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(students[i].studentId, id) == 0) {
            return 1;
        }
    }
    return 0; 
}

Student* loadAndSaveStudents(int* validCountOut) {
    FILE *csvFile, *datFile;
    char line[256];
    Student* students;
    int capacity = 50; 
    int count = 0;     
    int rejected = 0;  
    Student temp;
    char *token;

    students = (Student*)malloc(capacity * sizeof(Student));
    if (students == NULL) {
        printf("Fatal Error: Memory allocation failed.\n");
        *validCountOut = 0;
        return NULL;
    }

    csvFile = fopen("data/students.csv", "r");
    if (csvFile == NULL) {
        printf("Error: Could not open data/students.csv\n");
        free(students); 
        *validCountOut = 0;
        return NULL;
    }

    while (fgets(line, sizeof(line), csvFile)) {
        line[strcspn(line, "\r\n")] = 0;

        if (strstr(line, "Student ID") != NULL) {
            continue; 
        }

        token = strtok(line, ",");
        if (token == NULL) continue;
        strcpy(temp.studentId, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(temp.name, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(temp.email, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(temp.course, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(temp.classType, token);

        if (!isValidEmail(temp.email)) {
            printf("Error: Invalid email %s - Record ignored\n", temp.email);
            rejected++;
            continue;
        }

        if (isDuplicateID(students, count, temp.studentId)) {
            printf("Error: Duplicate Student ID %s - Record ignored\n", temp.studentId);
            rejected++;
            continue;
        }

        if (count >= capacity) {
            capacity *= 2;
            students = (Student*)realloc(students, capacity * sizeof(Student));
            if (students == NULL) {
                printf("Fatal Error: Memory reallocation failed.\n");
                fclose(csvFile);
                *validCountOut = count;
                return NULL;
            }
        }

        students[count] = temp;
        count++;
    }
    fclose(csvFile);

    printf("Loaded %d valid records, %d records rejected\n", count, rejected);

    datFile = fopen("data/students.dat", "wb");
    if (datFile != NULL) {
        fwrite(students, sizeof(Student), count, datFile);
        fclose(datFile);
    } else {
        printf("Error: Could not create students.dat\n");
    }

    *validCountOut = count;
    return students;
}

void freeStudents(Student* students) {
    if (students != NULL) {
        free(students);
    }
}