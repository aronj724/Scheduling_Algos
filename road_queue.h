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
#ifndef ROADQUEUE_H
#define ROADQUEUE_H
#include "robot.h"
#include "dock_queue.h"

typedef struct RoadQueueNode {
    Robot *value;
    struct RoadQueueNode *next;
    struct RoadQueueNode *prev;
} RoadQueueNode;

typedef struct RoadQueue {
    int size;
    RoadQueueNode *head;
    RoadQueueNode *tail;

} RoadQueue;

RoadQueue *new_road_queue();
void push_road_queue(RoadQueue *queue, Robot *rob);
Robot *pop_road_queue(RoadQueue *queue);
void decrement(RoadQueue *queue, DockQueue *dockqueue);
void print_road_queue(RoadQueue *queue);
#endif