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
Robot *pop_dock_queue(DockQueue *queue);
void print_dock_queue(DockQueue *queue);
#endif
