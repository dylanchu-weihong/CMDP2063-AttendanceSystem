#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include "students.h"
#include "schedule.h"

/* Structure for Check-in Records */
typedef struct {
    char studentId[20];
    char classId[50];
    char classType[20];
    char date[15];       /* YYYY-MM-DD */
    char timestamp[50];  /* Full date and time string */
    char status[15];     /* PRESENT, LATE, or REJECTED */
} Attendance;

/* Function Prototype */
void processCheckin(Student* students, int studentCount, Session* schedule, int scheduleCount, const char* studentId);

#endif