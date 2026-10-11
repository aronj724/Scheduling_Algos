#ifndef ROBOT_H
#define ROBOT_H
typedef struct Robot {
    int robotID;
    int *remaing_legs;
    int charged_minutes;
    int delivery_minutes;
    int shift_time;
    int legs_count;

} Robot;

void printRobot(Robot *rob);
#endif