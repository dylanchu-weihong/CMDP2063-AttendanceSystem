#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "reports.h"

/* Helper to get today's day string */
static const char* getTodayString(void) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    switch(tm_info->tm_wday) {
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

/* === REPORTING COMMANDS === */

void generateClassReport(const char* classId, const char* dateFilter) {
    FILE* file = fopen("data/attendance.csv", "r");
    char line[256];
    char f_stu[50], f_cls[50], f_type[50], f_date[50], f_time[50], f_status[50];
    char* token;
    int count = 0;

    if (!file) {
        printf("Error: No attendance records found.\n");
        return;
    }

    printf("\n--- Attendance Report: Class %s ---\n", classId);
    if (dateFilter) printf("Filter: Date = %s\n", dateFilter);
    printf("%-15s | %-15s | %-25s | %-10s\n", "Student ID", "Date", "Timestamp", "Status");
    printf("---------------------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), file)) {
        char lineCopy[256];
        strcpy(lineCopy, line);
        lineCopy[strcspn(lineCopy, "\r\n")] = 0;

        token = strtok(lineCopy, ","); if(token) strcpy(f_stu, token); else continue;
        token = strtok(NULL, ",");     if(token) strcpy(f_cls, token); else continue;
        token = strtok(NULL, ",");     if(token) strcpy(f_type, token); else continue;
        token = strtok(NULL, ",");     if(token) strcpy(f_date, token); else continue;
        token = strtok(NULL, ",");     if(token) strcpy(f_time, token); else continue;
        token = strtok(NULL, ",");     if(token) strcpy(f_status, token); else continue;

        if (strcmp(f_cls, classId) == 0) {
            if (dateFilter == NULL || strcmp(f_date, dateFilter) == 0) {
                printf("%-15s | %-15s | %-25s | %-10s\n", f_stu, f_date, f_time, f_status);
                count++;
            }
        }
    }
    fclose(file);
    printf("---------------------------------------------------------------------------\n");
    printf("Total Records: %d\n\n", count);
}

void generateStudentReport(const char* studentId, const char* outputFile) {
    FILE* file = fopen("data/attendance.csv", "r");
    FILE* out = NULL;
    char line[256];
    char f_stu[50], f_cls[50], f_type[50], f_date[50], f_time[50], f_status[50];
    char* token;
    int count = 0;

    if (!file) {
        printf("Error: No attendance records found.\n");
        return;
    }

    if (outputFile) {
        out = fopen(outputFile, "w");
        if (!out) {
            printf("Error: Could not create output file %s\n", outputFile);
            fclose(file);
            return;
        }
        fprintf(out, "Student ID,Class ID,Class Type,Date,Timestamp,Status\n");
    }

    printf("\n--- Attendance History: Student %s ---\n", studentId);
    printf("%-15s | %-12s | %-15s | %-10s\n", "Class ID", "Type", "Date", "Status");
    printf("------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), file)) {
        char lineCopy[256];
        strcpy(lineCopy, line);
        lineCopy[strcspn(lineCopy, "\r\n")] = 0;

        token = strtok(lineCopy, ","); if(token) strcpy(f_stu, token); else continue;
        token = strtok(NULL, ",");     if(token) strcpy(f_cls, token); else continue;
        token = strtok(NULL, ",");     if(token) strcpy(f_type, token); else continue;
        token = strtok(NULL, ",");     if(token) strcpy(f_date, token); else continue;
        token = strtok(NULL, ",");     if(token) strcpy(f_time, token); else continue;
        token = strtok(NULL, ",");     if(token) strcpy(f_status, token); else continue;

        if (strcmp(f_stu, studentId) == 0) {
            printf("%-15s | %-12s | %-15s | %-10s\n", f_cls, f_type, f_date, f_status);
            if (out) fprintf(out, "%s,%s,%s,%s,%s,%s\n", f_stu, f_cls, f_type, f_date, f_time, f_status);
            count++;
        }
    }
    fclose(file);
    if (out) {
        fclose(out);
        printf("\nSuccessfully exported to %s\n", outputFile);
    }
    printf("Total Records: %d\n\n", count);
}

/* === ADMINISTRATIVE COMMANDS === */

void showScheduleToday(Session* schedule, int scheduleCount) {
    int i;
    const char* today = getTodayString();
    printf("\n--- Scheduled Classes for Today (%s) ---\n", today);
    for (i = 0; i < scheduleCount; i++) {
        if (strcmp(schedule[i].day, today) == 0) {
            printf("%-15s (%s) | %02d:%02d - %02d:%02d\n", 
                schedule[i].classId, schedule[i].classType,
                schedule[i].startTime.hour, schedule[i].startTime.minute,
                schedule[i].endTime.hour, schedule[i].endTime.minute);
        }
    }
    printf("\n");
}

void showActiveClasses(Session* schedule, int scheduleCount) {
    int i, currentMins, startMins, endMins;
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    const char* today = getTodayString();
    
    currentMins = tm_info->tm_hour * 60 + tm_info->tm_min;
    
    printf("\n--- Active or Upcoming Classes (Next 1 Hour) ---\n");
    for (i = 0; i < scheduleCount; i++) {
        if (strcmp(schedule[i].day, today) == 0) {
            startMins = schedule[i].startTime.hour * 60 + schedule[i].startTime.minute;
            endMins = schedule[i].endTime.hour * 60 + schedule[i].endTime.minute;
            
            /* Check if currently active OR starting within 60 mins */
            if ((currentMins >= startMins && currentMins <= endMins) || 
                (startMins > currentMins && startMins - currentMins <= 60)) {
                printf("%-15s (%s) | %02d:%02d - %02d:%02d | %s\n", 
                    schedule[i].classId, schedule[i].classType,
                    schedule[i].startTime.hour, schedule[i].startTime.minute,
                    schedule[i].endTime.hour, schedule[i].endTime.minute,
                    (currentMins >= startMins) ? "ACTIVE NOW" : "STARTING SOON");
            }
        }
    }
    printf("\n");
}

void modifyAttendance(const char* studentId, const char* classId, const char* newStatus) {
    FILE* inFile = fopen("data/attendance.csv", "r");
    FILE* outFile = fopen("data/temp.csv", "w");
    char line[256];
    char f_stu[50], f_cls[50];
    char* token;
    int modified = 0;

    if (!inFile || !outFile) {
        printf("Error: Cannot access attendance data.\n");
        if (inFile) fclose(inFile);
        if (outFile) fclose(outFile);
        return;
    }

    while (fgets(line, sizeof(line), inFile)) {
        char lineCopy[256], originalLine[256];
        strcpy(lineCopy, line);
        strcpy(originalLine, line); /* Keep original to write verbatim if no match */
        lineCopy[strcspn(lineCopy, "\r\n")] = 0;

        token = strtok(lineCopy, ","); if(token) strcpy(f_stu, token); else continue;
        token = strtok(NULL, ",");     if(token) strcpy(f_cls, token); else continue;

        if (strcmp(f_stu, studentId) == 0 && strcmp(f_cls, classId) == 0) {
            /* Found the record, replace the status */
            char f_type[50], f_date[50], f_time[50];
            token = strtok(NULL, ","); if(token) strcpy(f_type, token);
            token = strtok(NULL, ","); if(token) strcpy(f_date, token);
            token = strtok(NULL, ","); if(token) strcpy(f_time, token);
            
            fprintf(outFile, "%s,%s,%s,%s,%s,%s\n", f_stu, f_cls, f_type, f_date, f_time, newStatus);
            modified = 1;
        } else {
            fprintf(outFile, "%s", originalLine); /* Write original untouched */
        }
    }
    
    fclose(inFile);
    fclose(outFile);
    
    remove("data/attendance.csv");
    rename("data/temp.csv", "data/attendance.csv");
    
    if (modified) printf("Success: Updated attendance status to %s\n", newStatus);
    else printf("Error: Record not found for Student %s in Class %s\n", studentId, classId);
}