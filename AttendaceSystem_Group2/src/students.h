#ifndef STUDENTS_H
#define STUDENTS_H

typedef struct {
    char studentId[20];
    char name[100];
    char email[100];
    char course[20];     
    char classType[20];  
} Student;

Student* loadAndSaveStudents(int* validCountOut);
void freeStudents(Student* students);

#endif