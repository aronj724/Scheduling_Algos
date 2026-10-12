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
#ifndef DOCKQUEUE_H
#define DOCKQUEUE_H
#include "robot.h"

typedef struct DockQueueNode {
    Robot *value;
    struct DockQueueNode *next;
} DockQueueNode;

typedef struct DockQueue {
    int size;
    DockQueueNode *head;
    DockQueueNode *tail;

} DockQueue;

DockQueue *new_dock_queue();
void push_dock_queue(DockQueue *queue, Robot *rob);
void increment(DockQueue *queue);
Robot *pop_dock_queue(DockQueue *queue);
void print_dock_queue(DockQueue *queue);
#endif
