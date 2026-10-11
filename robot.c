#include <stdio.h>
#include "robot.h"

void printRobot(Robot *rob){
    printf("Robot ID: %d\n", rob->robotID);
    printf("Charged Minutes %d\n", rob->charged_minutes);
    printf("Delivery Minutes: %d\n", rob->delivery_minutes);
    printf("Shift Time: %d\n", rob->shift_time);
    printf("Leg Count: %d\n", rob->legs_count);
    printf("Remaing Legs: [");
    for(int i=0; i<rob->legs_count-1; i++){
        printf("%d, ",rob->remaing_legs[i]);
    }
    printf("%d]\n\n",rob->remaing_legs[rob->legs_count-1]);

}