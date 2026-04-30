CC = gcc
CFLAGS = -Wall -ansi -pedantic -Werror -g
OBJ = src/main.o src/students.o src/schedule.o src/attendance.o src/reports.o

all: attendance

attendance: $(OBJ)
	$(CC) $(CFLAGS) -o attendance $(OBJ)

# Rule to compile .c files into .o files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Required by rubric: Clean target to remove compiled files
clean:
	rm -f src/*.o attendance data/*.dat

# Required by rubric: Run target with sample parameters
run: attendance
	./attendance --help