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
#include "road_queue.h"



RoadQueue *new_road_queue(){
    RoadQueue *queue = (RoadQueue*)malloc(sizeof(RoadQueue));
    queue->size = 0;
    queue->head = NULL;
    queue->tail = NULL;
    return queue;
};

void push_road_queue(RoadQueue *queue, Robot *rob){
    RoadQueueNode *node = (RoadQueueNode*)malloc(sizeof(RoadQueueNode));
    node->value = rob;
    node->next = NULL;
    node->prev = NULL;
    // special case if we are adding to empty queue
    if(queue->size == 0){
        queue->head = node;
        queue->tail = node;
    }
    else{
        // start from the end and move curr to the left(prev) until it is not strictly less than the curr and put it right behind curr
        RoadQueueNode *curr = queue->tail;
        while(curr != NULL && node->value->remaining_time_in_current_leg < curr->value->remaining_time_in_current_leg){
            curr = curr->prev;
        }
        if(curr == queue->tail){
            // if the node you want to add is the biggest(ideal case)
            queue->tail->next = node;
            node->prev = queue->tail;
            queue->tail = node;
        }
        else if(curr == NULL){
            // if the node you want the add is the smallest(worst case)
            node->next = queue->head;
            queue->head->prev = node;
            queue->head = node;
        }
        else{
            // all other cases(average case)
            RoadQueueNode *curr_next = curr->next;
            curr->next = node;
            node->prev = curr;
            node->next = curr_next;
            curr_next->prev = node;
        }      
    }
    queue->size++;
};

Robot *pop_road_queue(RoadQueue *queue){
    // cannot remove from empty queue
    if(queue->size == 0){
        printf("Cannot pop when there are no items in the queue\n");
        return 0;
    }
    RoadQueueNode *head = queue->head;
    Robot *rob = head->value;
    queue->head = queue->head->next;
    // make sure the previous to head is NULL and not referencing a Robot*
    if(queue->head != NULL){
        queue->head->prev = NULL;
    }
    // if the quue only had one element it becomes emtpy
    if(queue->size == 1){
        queue->tail = NULL;
    }
    free(head);
    queue->size--;
    return rob;
};

void print_road_queue(RoadQueue *queue){
    printf("---------------------------------------------------Start Printing Road Queue---------------------------------------------------\n");
    RoadQueueNode *curr = queue->head;
    while(curr != NULL){
        printRobot(curr->value);
        curr = curr->next;
    }
    printf("---------------------------------------------------End Printing Road Queue-----------------------------------------------------\n");

};

void decrement(RoadQueue *queue, DockQueue *dockqueue){
    RoadQueueNode *curr = queue->head;
    int number_of_nodes_to_be_popped = 0;
    while(curr != NULL){
        curr->value->remaining_time_in_current_leg--;
        curr->value->delivery_minutes++;
        curr->value->shift_time++;
        if(curr->value->remaining_time_in_current_leg == 0){
            curr->value->current_leg++;
            curr->value->remaining_time_in_current_leg = curr->value->remaing_legs[curr->value->current_leg];
            curr = curr->next;
            push_dock_queue(dockqueue, pop_road_queue(queue));

        }
        else{
            curr = curr->next; 
        }
    }
};