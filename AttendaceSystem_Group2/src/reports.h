#ifndef REPORTS_H
#define REPORTS_H

#include "schedule.h"

/* Report Commands */
void generateClassReport(const char* classId, const char* dateFilter);
void generateStudentReport(const char* studentId, const char* outputFile);

/* Administrative Commands */
void showScheduleToday(Session* schedule, int scheduleCount);
void showActiveClasses(Session* schedule, int scheduleCount);
void modifyAttendance(const char* studentId, const char* classId, const char* newStatus);

#endif