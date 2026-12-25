# Single Programmer Affidavit
# I the undersigned promise that the submitted assignment is my own work. While I was
# free to discuss ideas with others, the work contained is my own. I recognize that
# should this not be the case; I will be subject to penalties as outlined in the course
# syllabus.
# Name: Aron Joseph
# Red ID: 132267197

# CC Make variable for compiler
CC=gcc
# -std=c++11  C/C++ variant to use, e.g. C++ 2011
# -Wall       show the necessary warning files
# -g3         include information for symbolic debugger e.g. gdb
CCFLAGS=-std=c11 -Wall -g3 -c

# object files
OBJS = main.o robot.o dock_queue.o road_queue.o simulation.o

# Program name
PROGRAM = chargebay

# Rules format:
# target : dependency1 dependency2 ... dependencyN
#     Command to make target, uses default rules if not specified

# First target is the one executed if you just type make
# make target specifies a specific target
# $^ is an example of a special variable.  It substitutes all dependencies
$(PROGRAM) : $(OBJS)
	$(CC) -o $(PROGRAM) $^

main.o : main.c simulation.h
	$(CC) $(CCFLAGS) -pthread main.c

dock_queue.o: dock_queue.c dock_queue.h 
	$(CC) $(CCFLAGS) dock_queue.c

road_queue.o: road_queue.c road_queue.h 
	$(CC) $(CCFLAGS) road_queue.c

robot.o: robot.c robot.h
	$(CC) $(CCFLAGS) robot.c

simulation.o: simulation.c simulation.h dock_queue.h road_queue.h shared_data.h robot.h
	$(CC) $(CCFLAGS) simulation.c



clean :
	rm -f *.o $(PROGRAM)

