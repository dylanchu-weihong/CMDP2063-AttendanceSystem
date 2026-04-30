#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "schedule.h"

/* Helper: Check if string is a valid weekday */
int isValidDay(const char* day) {
    return (strcmp(day, "Monday") == 0 || strcmp(day, "Tuesday") == 0 ||
            strcmp(day, "Wednesday") == 0 || strcmp(day, "Thursday") == 0 ||
            strcmp(day, "Friday") == 0);
}

/* Helper: Check for unique Class IDs */
int isUniqueClassID(Session* schedule, int count, const char* id) {
    int i;
    for(i = 0; i < count; i++) {
        if(strcmp(schedule[i].classId, id) == 0) {
            return 0; /* Not unique */
        }
    }
    return 1; 
}

/* Core Milestone 2 Function */
Session* loadSchedule(int* scheduleCountOut) {
    FILE* csvFile;
    char line[256];
    Session* schedule;
    int capacity = 20;
    int count = 0;
    Session temp;
    char* token;
    int s_hour, s_min, e_hour, e_min; /* Temporary vars for time parsing */

    /* 1. Dynamically allocate memory */
    schedule = (Session*)malloc(capacity * sizeof(Session));
    if (schedule == NULL) {
        printf("Fatal Error: Memory allocation failed for schedule.\n");
        *scheduleCountOut = 0;
        return NULL;
    }

    /* 2. Open the CSV file */
    csvFile = fopen("data/schedule.csv", "r");
    if (csvFile == NULL) {
        printf("Error: Could not open data/schedule.csv\n");
        free(schedule);
        *scheduleCountOut = 0;
        return NULL;
    }

    /* 3. Read line by line */
    while (fgets(line, sizeof(line), csvFile)) {
        line[strcspn(line, "\r\n")] = 0;

        /* Skip header row */
        if (strstr(line, "Class ID") != NULL) continue;

        /* Tokenize the 5 columns */
        token = strtok(line, ",");
        if (token == NULL) continue;
        strcpy(temp.classId, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(temp.classType, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(temp.day, token);

        /* Parse Start Time (HH:MM) using sscanf */
        token = strtok(NULL, ",");
        if (token == NULL) continue;
        if (sscanf(token, "%d:%d", &s_hour, &s_min) != 2) continue;
        temp.startTime.hour = s_hour;
        temp.startTime.minute = s_min;

        /* Parse End Time (HH:MM) using sscanf */
        token = strtok(NULL, ",");
        if (token == NULL) continue;
        if (sscanf(token, "%d:%d", &e_hour, &e_min) != 2) continue;
        temp.endTime.hour = e_hour;
        temp.endTime.minute = e_min;

        /* 4. Validation Rules */
        if (!isUniqueClassID(schedule, count, temp.classId)) {
            printf("Error: Duplicate Class ID %s ignored.\n", temp.classId);
            continue;
        }
        
        if (strcmp(temp.classType, "Lecture") != 0 && strcmp(temp.classType, "Tutorial") != 0) {
            printf("Error: Invalid Class Type for %s ignored.\n", temp.classId);
            continue;
        }
        
        if (!isValidDay(temp.day)) {
            printf("Error: Invalid day for %s ignored.\n", temp.classId);
            continue;
        }
        
        /* Time validation: End time must be strictly after start time */
        /* Convert both to total minutes from midnight for easy comparison */
        if ((e_hour * 60 + e_min) <= (s_hour * 60 + s_min)) {
            printf("Error: End time is not after start time for %s.\n", temp.classId);
            continue;
        }

        /* 5. Manage Memory */
        if (count >= capacity) {
            capacity *= 2;
            schedule = (Session*)realloc(schedule, capacity * sizeof(Session));
            if (schedule == NULL) {
                printf("Fatal Error: Memory reallocation failed.\n");
                fclose(csvFile);
                *scheduleCountOut = count;
                return NULL;
            }
        }

        /* Passed all tests! Add to array */
        schedule[count] = temp;
        count++;
    }
    fclose(csvFile);

    printf("Loaded %d valid class schedule records\n", count);
    
    *scheduleCountOut = count;
    return schedule;
}

void freeSchedule(Session* schedule) {
    if (schedule != NULL) {
        free(schedule);
    }
}