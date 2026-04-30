#ifndef SCHEDULE_H
#define SCHEDULE_H

/* Nested structure for HH:MM format */
typedef struct {
    int hour;
    int minute;
} Time;

/* Structure for Class Schedule Data */
typedef struct {
    char classId[50];
    char classType[20];
    char day[15];
    Time startTime;
    Time endTime;
} Session;

/* Function prototypes */
Session* loadSchedule(int* scheduleCountOut);
void freeSchedule(Session* schedule);

#endif