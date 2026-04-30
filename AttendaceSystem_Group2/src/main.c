#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "students.h"
#include "schedule.h"
#include "attendance.h"
#include "reports.h"

int main(int argc, char *argv[]) {
    Student* studentDatabase;
    int totalValidStudents = 0;

    Session* scheduleDatabase;
    int totalValidSessions= 0;

    printf("--- System Boot: Loading Data ---\n");
    
    studentDatabase = loadAndSaveStudents(&totalValidStudents);

    if (totalValidStudents > 0 && studentDatabase != NULL) {
        printf("\nSuccess! First student in memory is: %s (%s)\n", 
                studentDatabase[0].name, 
                studentDatabase[0].studentId);
    }

    scheduleDatabase = loadSchedule(&totalValidSessions);

    if(totalValidSessions > 0 && scheduleDatabase != NULL){
        printf("Success! First class in memory is: %s (%s)\n\n", 
            scheduleDatabase[0].classId, 
            scheduleDatabase[0].day);
    }

    if (argc < 2 || strcmp(argv[1], "--help") == 0) {
        printf("\n--- Command-Line Attendance Tracking System ---\n");
        printf("Usage:\n");
        printf("  ./attendance --checkin <StudentID>\n");
        printf("  ./attendance --schedule\n");
        printf("  ./attendance --active\n");
        printf("  ./attendance --report --class <ClassID> [--date <YYYY-MM-DD>]\n");
        printf("  ./attendance --report --student <StudentID> [--output <file.csv>]\n");
        printf("  ./attendance --modify --student <ID> --class <ClassID> --status <STATUS>\n");
    }
    else if (strcmp(argv[1], "--checkin") == 0 && argc >= 3) {
        processCheckin(studentDatabase, totalValidStudents, scheduleDatabase, totalValidSessions, argv[2]);
    }
    else if (strcmp(argv[1], "--schedule") == 0) {
        showScheduleToday(scheduleDatabase, totalValidSessions);
    }
    else if (strcmp(argv[1], "--active") == 0) {
        showActiveClasses(scheduleDatabase, totalValidSessions);
    }
    else if (strcmp(argv[1], "--report") == 0) {
        if (argc >= 4 && strcmp(argv[2], "--class") == 0) {
            if (argc >= 6 && strcmp(argv[4], "--date") == 0) {
                generateClassReport(argv[3], argv[5]);
            } else {
                generateClassReport(argv[3], NULL);
            }
        }
        else if (argc >= 4 && strcmp(argv[2], "--student") == 0) {
            if (argc >= 6 && strcmp(argv[4], "--output") == 0) {
                generateStudentReport(argv[3], argv[5]);
            } else {
                generateStudentReport(argv[3], NULL);
            }
        } else {
            printf("Error: Invalid report arguments.\n");
        }
    }
    else if (strcmp(argv[1], "--modify") == 0 && argc >= 8) {
        if (strcmp(argv[2], "--student") == 0 && strcmp(argv[4], "--class") == 0 && strcmp(argv[6], "--status") == 0) {
            modifyAttendance(argv[3], argv[5], argv[7]);
        } else {
            printf("Error: Invalid modify syntax.\n");
        }
    }
    else {
        printf("Error: Unknown command or missing arguments. Use --help for usage.\n");
    }

    printf("\n"); /*Spacer Line*/

    if(argc >= 3 && strcmp(argv[1], "--checkin") == 0){
        processCheckin(studentDatabase, totalValidStudents, scheduleDatabase, totalValidSessions, argv[2]);
    }else{
        printf("Usage:\n");
        printf("    ./attendance --checkin <StudentID>\n");
    }

    freeStudents(studentDatabase);
    freeSchedule(scheduleDatabase);

    return 0;
}