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
    queue->tail = node;
    queue->size++;
};

void increment(DockQueue *queue){
    DockQueueNode *curr = queue->head;
    while(curr != NULL){
        curr->value->shift_time++;
        curr = curr->next;
    }
}

Robot *pop_dock_queue(DockQueue *queue){
    // cannot remove from empty queue
    if(queue->size == 0){
        return NULL;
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
    printf("---------------------------------------------------Start Printing Dock Queue---------------------------------------------------\n");
    while(curr != NULL){
        printRobot(curr->value);
        curr = curr->next;
    }
    printf("---------------------------------------------------End Printing Dock Queue-----------------------------------------------------\n");

};