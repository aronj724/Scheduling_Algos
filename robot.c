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
#include <stdio.h>
#include "robot.h"

void printRobot(Robot *rob){
    printf("Robot ID: %d\n", rob->robotID);
    printf("Charged Minutes %d\n", rob->charged_minutes);
    printf("Delivery Minutes: %d\n", rob->delivery_minutes);
    printf("Shift Time: %d\n", rob->shift_time);
    printf("Leg Count: %d\n", rob->legs_count);
    printf("Current Leg: %d\n", rob->current_leg);
    printf("Remaining Time in Current Leg: %d\n", rob->remaining_time_in_current_leg);
    printf("Remaing Legs: [");
    for(int i=0; i<rob->legs_count-1; i++){
        printf("%d, ",rob->remaing_legs[i]);
    }
    printf("%d]\n\n",rob->remaing_legs[rob->legs_count-1]);

}