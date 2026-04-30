#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "attendance.h"

/* Helper: Get string day from system time integer */
const char* getDayOfWeek(int wday) {
    switch(wday) {
        case 1: return "Monday";
        case 2: return "Tuesday";
        case 3: return "Wednesday";
        case 4: return "Thursday";
        case 5: return "Friday";
        case 6: return "Saturday";
        case 0: return "Sunday";
        default: return "Unknown";
    }
}

/* Helper: Check if student already checked in today */
int hasCheckedIn(const char* studentId, const char* classId, const char* date) {
    FILE* file = fopen("data/attendance.csv", "r");
    char line[256];
    char f_stu[50], f_cls[50], f_type[50], f_date[50];
    char* token;
    
    if (file == NULL) return 0; /* File doesn't exist yet, so no duplicates! */
    
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = 0;
        
        token = strtok(line, ",");
        if(token) strcpy(f_stu, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(f_cls, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(f_type, token); 
        
        token = strtok(NULL, ",");
        if(token) strcpy(f_date, token);
        
        /* If ID, Class, and Date match perfectly, it's a duplicate */
        if (strcmp(f_stu, studentId) == 0 && strcmp(f_cls, classId) == 0 && strcmp(f_date, date) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

/* Core Milestone 3 Check-In Function */
void processCheckin(Student* students, int studentCount, Session* schedule, int scheduleCount, const char* studentId) {
    /* C89 Rule: ALL vars at the top! */
    int i;
    Student* currentStudent = NULL;
    Session* matchedSession = NULL;
    time_t t;
    struct tm *tm_info;
    const char* currentDay;
    int currentMins, startMins, endMins;
    char currentDate[15];
    char timestamp[50];
    char status[15];
    FILE* logFile;
    
    /* 1. Get Live System Time */
    t = time(NULL);
    tm_info = localtime(&t);
    currentDay = getDayOfWeek(tm_info->tm_wday);
    currentMins = tm_info->tm_hour * 60 + tm_info->tm_min; /* Minutes since midnight */
    
    strftime(currentDate, 15, "%Y-%m-%d", tm_info);
    strftime(timestamp, 50, "%A, %Y-%m-%d, %H:%M", tm_info);
    
    printf("Checking in at: %s\n", timestamp);
    
    /* 2. Find Student in Database */
    for (i = 0; i < studentCount; i++) {
        if (strcmp(students[i].studentId, studentId) == 0) {
            currentStudent = &students[i];
            break;
        }
    }
    
    if (currentStudent == NULL) {
        printf("Error: Student ID %s not found in system.\n", studentId);
        return;
    }
    
    /* 3. Find Matching Class Session */
    for (i = 0; i < scheduleCount; i++) {
        /* Check if the Course code matches AND the Class Type matches AND it's scheduled for today */
        if (strncmp(schedule[i].classId, currentStudent->course, strlen(currentStudent->course)) == 0 && 
            strcmp(schedule[i].classType, currentStudent->classType) == 0 &&
            strcmp(schedule[i].day, currentDay) == 0) {
            matchedSession = &schedule[i];
            break;
        }
    }
    
    if (matchedSession == NULL) {
        printf("Status: REJECTED\nError: No matching class found for %s today.\n", currentStudent->name);
        return;
    }
    
    /* 4. Determine PRESENT, LATE, or REJECTED */
    startMins = matchedSession->startTime.hour * 60 + matchedSession->startTime.minute;
    endMins = matchedSession->endTime.hour * 60 + matchedSession->endTime.minute;
    
    if (currentMins >= startMins && currentMins <= endMins) {
        strcpy(status, "PRESENT");
    } else if (currentMins > endMins && currentMins <= endMins + 60) {
        strcpy(status, "LATE");
    } else {
        printf("Status: REJECTED\nError: Outside class window and grace period.\n");
        return;
    }
    
    /* 5. Check for Duplicate Check-in */
    if (hasCheckedIn(studentId, matchedSession->classId, currentDate)) {
        printf("Error: Already checked in to %s on %s\n", matchedSession->classId, currentDate);
        return;
    }
    
    /* 6. Save to Log File */
    logFile = fopen("data/attendance.csv", "a"); /* 'a' mode appends to the file */
    if (logFile) {
        fprintf(logFile, "%s,%s,%s,%s,%s,%s\n", 
            studentId, matchedSession->classId, matchedSession->classType, 
            currentDate, timestamp, status);
        fclose(logFile);
    }
    
    /* Expected Output Format */
    printf("Matched class: %s (%s)\n", matchedSession->classId, matchedSession->classType);
    printf("Check-in successful Status: %s\n", status);
}