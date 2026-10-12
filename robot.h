/*
Single Programmer Affidavit
I the undersigned promise that the submitted assignment is my own work. While I was
free to discuss ideas with others, the work contained is my own. I recognize that
should this not be the case; I will be subject to penalties as outlined in the course
syllabus.
Name: Aron Joseph
Red ID: 132267197
Name: Aron Joseph
RedID: 132267197
*/
#ifndef ROBOT_H
#define ROBOT_H
typedef struct Robot {
    int robotID;
    int *remaing_legs;
    int charged_minutes;
    int delivery_minutes;
    int shift_time;
    int legs_count;
    int current_leg;
    int remaining_time_in_current_leg;

} Robot;

void printRobot(Robot *rob);
#endif