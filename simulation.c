/*
Single Programmer Affidavit
I the undersigned promise that the submitted assignment is my own work. While I was
free to discuss ideas with others, the work contained is my own. I recognize that
should this not be the case; I will be subject to penalties as outlined in the course
syllabus.
Name: Aron Joseph
Red ID: 132267197
*/
#include "simulation.h"
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
void *run_simulation(void *data){
    SharedData *shared_data = (SharedData*)data;
    DockQueue *dock_queue = shared_data->dock_queue;
    RoadQueue *road_queue =  shared_data->road_queue;
    int num_robots = shared_data->num_robots;
    Robot **robot_list = shared_data->robot_list;
    int time_elapsed = STARTING_TIME;
    
    // push all the robots to the dock queue and make the robot list filed with null values this will become the completed list 
    for(int i = 0; i < num_robots; i++){
        push_dock_queue(dock_queue,robot_list[i]);
        robot_list[i] = NULL;
    }
    Robot **completed_list = robot_list;
    int size_completed_list = INITIAL_LIST_SIZE;
    Robot *charging_dock = NULL;
    if(shared_data->strategy == ROUND_ROBIN){
        // round robin should run until both queues become empty
        while(dock_queue->size != 0 || road_queue->size != 0){
            charging_dock = pop_dock_queue(dock_queue);\
            // maximum charge cap iterations
            for(int i = 0; i < shared_data->charge_cap; i++){
                time_elapsed++;
                increment(dock_queue);
                decrement(road_queue, dock_queue);
                if(charging_dock != NULL){
                    charging_dock->remaining_time_in_current_leg--;
                    charging_dock->charged_minutes++;
                    charging_dock->shift_time++;
                    // if the robot on the charging dock finishes
                    if(charging_dock->remaining_time_in_current_leg == 0){
                        break;
                    }
                }
                // if the dock_queue goes from empty to non empt
                if(charging_dock == NULL && dock_queue->size > 0){
                    break;
                }
            }
            if(charging_dock != NULL){
                // if the charge leg was completed
                if(charging_dock->remaining_time_in_current_leg == 0){
                    charging_dock->current_leg++;
                    // if the robot is done with all the legs
                    if(charging_dock->current_leg >= charging_dock->legs_count){
                        printf("R%d: charged minutes = %d, delivery minutes = %d, time elapsed = %d, shift complete\n", charging_dock->robotID, charging_dock->charged_minutes, charging_dock->delivery_minutes, time_elapsed);
                        completed_list[size_completed_list] = charging_dock;
                        size_completed_list++;
                    }
                    else{
                        printf("R%d: charged minutes = %d, delivery minutes = %d, time elapsed = %d, departs on delivery\n", charging_dock->robotID, charging_dock->charged_minutes, charging_dock->delivery_minutes, time_elapsed);
                        charging_dock->remaining_time_in_current_leg = charging_dock->remaing_legs[charging_dock->current_leg];
                        push_road_queue(road_queue, charging_dock);
                    }
                }
                else{
                    printf("R%d: charged minutes = %d, delivery minutes = %d, time elapsed = %d, charge cap reached\n", charging_dock->robotID, charging_dock->charged_minutes, charging_dock->delivery_minutes, time_elapsed);
                    push_dock_queue(dock_queue, charging_dock);
                }
            }
        }
        
    }
    else{
        //fcfs essentially like round robin just with out time quantum
        while(dock_queue->size != 0 || road_queue->size != 0){
            charging_dock = pop_dock_queue(dock_queue);
            // maximum charge cap iterations
            // need to wait until there is a Robot on charging dock
            while(charging_dock == NULL){
                time_elapsed++;
                decrement(road_queue, dock_queue);
                charging_dock = pop_dock_queue(dock_queue);
            }
            for(int i = 0; i < charging_dock->remaining_time_in_current_leg; i++){
                time_elapsed++;
                increment(dock_queue);
                decrement(road_queue, dock_queue);
                charging_dock->charged_minutes++;
                charging_dock->shift_time++;
            }
            charging_dock->current_leg++;
            // if the robot is done with all the legs
            if(charging_dock->current_leg >= charging_dock->legs_count){
                printf("R%d: charged minutes = %d, delivery minutes = %d, time elapsed = %d, shift complete\n", charging_dock->robotID, charging_dock->charged_minutes, charging_dock->delivery_minutes, time_elapsed);
                completed_list[size_completed_list] = charging_dock;
                size_completed_list++;
            }
            else{
                printf("R%d: charged minutes = %d, delivery minutes = %d, time elapsed = %d, departs on delivery\n", charging_dock->robotID, charging_dock->charged_minutes, charging_dock->delivery_minutes, time_elapsed);
                charging_dock->remaining_time_in_current_leg = charging_dock->remaing_legs[charging_dock->current_leg];
                push_road_queue(road_queue, charging_dock);
            } 
        }
    }  
    //print shift and queue times
    for(int i = 0; i < size_completed_list; i++){
        printf("R%d: shift time = %d, queue time = %d\n", completed_list[i]->robotID, completed_list[i]->shift_time, completed_list[i]->shift_time-completed_list[i]->charged_minutes-completed_list[i]->delivery_minutes);
    }

    shared_data->status = SIMULATION_FINISHED;
    pthread_exit(0);

}