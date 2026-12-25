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
typedef struct SharedData {
    RoadQueue *road_queue;
    DockQueue *dock_queue;
    Robot **robot_list;
    int strategy;
    int charge_cap;
    int num_robots;
    int status;

} SharedData;