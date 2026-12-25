/*
Single Programmer Affidavit
I the undersigned promise that the submitted assignment is my own work. While I was
free to discuss ideas with others, the work contained is my own. I recognize that
should this not be the case; I will be subject to penalties as outlined in the course
syllabus.
Name: Aron Joseph
Red ID: 132267197
*/
#include "dock_queue.h"
#include "road_queue.h"
#include "robot.h"
#include "shared_data.h"
#define STARTING_TIME 0
#define INITIAL_LIST_SIZE 0
#define SIMULATION_FINISHED 1
#define SIMULATION_NOT_FINISHED 0
#define ROUND_ROBIN 1
#define FCFS 0;

void *run_simulation(void *data);