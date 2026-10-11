#include <stdlib.h>
#include <stdio.h>
#include "dock_queue.h"

DockQueue *new_dock_queue(){
    DockQueue *queue = (DockQueue*)malloc(sizeof(DockQueue));
    queue->size = 0;
    queue->head = NULL;
    queue->tail = NULL;
    return queue;
};

void push_dock_queue(DockQueue *queue, Robot *rob){
    DockQueueNode *node = (DockQueueNode*)malloc(sizeof(DockQueueNode));
    node->value = rob;
    node->next = NULL;
    // special case if we are adding to empty queue
    if(queue->size == 0){
        queue->head = node;
        queue->tail = node;
    }
    else{
        queue->tail->next = node;
    }
    queue->size++;
};

Robot *pop_dock_queue(DockQueue *queue){
    // cannot remove from empty queue
    if(queue->size == 0){
        printf("Cannot pop when there are no items in the queue");
        return 0;
    }
    DockQueueNode *head = queue->head;
    Robot *rob = head->value;
    queue->head = queue->head->next;
    // if the quue only had one element it becomes emtpy
    if(queue->size == 1){
        queue->tail = NULL;
    }
    free(head);
    queue->size--;
    return rob;
};

void print_dock_queue(DockQueue *queue){
    DockQueueNode *curr = queue->head;
    while(curr != NULL){
        printRobot(curr->value);
        curr = curr->next;
    }
};