/*
Single Programmer Affidavit
I the undersigned promise that the submitted assignment is my own work. While I was
free to discuss ideas with others, the work contained is my own. I recognize that
should this not be the case; I will be subject to penalties as outlined in the course
syllabus.
Name: Aron Joseph
Red ID: 132267197
*/
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <getopt.h>
#include <pthread.h>
#include "robot.h"
#include "dock_queue.h"
#include "road_queue.h"
#include "simulation.h"
#define DEFAULT_CHARGE_CAP 2
#define BADFLAG -1
#define NORMAL_EXIT 0
#define MAX_CHARS_IN_LINE 128
#define CHARGE_CAP_MINIMUM 0
#define INITIAL_ROBOT_ATTRIBUTE 0
#define MINIMUM_LEG_VALUE 0


int main(int argc, char **argv){
    /*
    Parsing the command line args "/chargebay filestring -s strategy -q charge_cap"
    */
    int opt;
    char *strategy = "fcfs";
    char *file_str = NULL;
    int charge_cap = DEFAULT_CHARGE_CAP;
      
    while((opt = getopt(argc, argv, "-:s:q:")) != -1){
        switch(opt){
            case 's':
                strategy = optarg;
                break;
            case 'q':
                charge_cap = atoi(optarg);
                break;
            case 1:
                file_str = optarg;
                break;
        }
    }
    /*
    Error checking the parsed arguments: make sure the file can be opened and make sure q>0 
    */
    FILE *file = fopen(file_str, "r");
    if (file == NULL){
        printf("Unable to open <<%s>>\n", file_str);
        exit(NORMAL_EXIT);
    }
    
    if (charge_cap <= CHARGE_CAP_MINIMUM){
        printf("Charge cap must be a number and bigger than 0\n");
        exit(NORMAL_EXIT);
    }

    /*
    Iterate through file to see how many line there are then Parse the file  and create robots and add to the robot list
    */
    int robot_list_capacity = INITIAL_LIST_SIZE;
    char line_buffer[MAX_CHARS_IN_LINE] = "";
    // check how many lines there are in the file for array memory allocation
    while (fgets(line_buffer, sizeof(line_buffer), file) != NULL){
        robot_list_capacity ++;
    }
    fclose(file);
    
    file = fopen(file_str, "r");
    Robot **robot_list = malloc(sizeof(Robot*)*robot_list_capacity);
    int robot_list_size = INITIAL_LIST_SIZE;
    while (fgets(line_buffer, sizeof(line_buffer), file) != NULL){
        if(line_buffer[strlen(line_buffer)-1]== '\n'){
            line_buffer[strlen(line_buffer)-1] = '\0';
        }
        printf("%s\n", line_buffer);
        // create copy of buffer so we can tokenize the buffer twice
        char line_buffer_copy[strlen(line_buffer)+1];
        strcpy(line_buffer_copy, line_buffer);
        Robot *rob = (Robot*)malloc(sizeof(Robot));
        rob->robotID = robot_list_size;
        rob->charged_minutes = INITIAL_ROBOT_ATTRIBUTE;
        rob->delivery_minutes = INITIAL_ROBOT_ATTRIBUTE;
        rob->shift_time = INITIAL_ROBOT_ATTRIBUTE;
        rob->current_leg = INITIAL_ROBOT_ATTRIBUTE;
        // create the legs int array from each line
        int number_legs_capacity = INITIAL_ROBOT_ATTRIBUTE;
        char *token = strtok(line_buffer, " ");
        // check if line is blank; this pass check how many tokens/ints there are
        if(strcmp(token, "") != 0){
            while(token != NULL){
                number_legs_capacity++;
                token = strtok(NULL, " ");
            }
        }
        if(number_legs_capacity % 2 != 1){
            printf("There must be an odd number of legs for each robot\n");
            exit(NORMAL_EXIT);
        }
        // allocate memory of the array and start filling it
        int *legs = (int*)malloc(sizeof(int)*number_legs_capacity);
        int number_legs = INITIAL_ROBOT_ATTRIBUTE;
        char *new_token = strtok(line_buffer_copy, " ");
        int leg = INITIAL_ROBOT_ATTRIBUTE;
        while(new_token != NULL){
            leg = atoi(new_token);
            if(leg <= MINIMUM_LEG_VALUE){
                printf("A leg duration must be bigger than 0\n");
                exit(NORMAL_EXIT);
            }
            legs[number_legs] = leg; 
            number_legs++;
            new_token = strtok(NULL, " ");
        }
        rob->remaing_legs = legs;
        rob->legs_count = number_legs;
        rob->remaining_time_in_current_leg = rob->remaing_legs[rob->current_leg];
        // add the robot to the list
        robot_list[robot_list_size] = rob;
        robot_list_size++;
    }
    fclose(file);
    //create dock and road queues
    DockQueue *dock_queue = new_dock_queue();
    RoadQueue *road_queue = new_road_queue();
    // create the pthreads
    pthread_attr_t pthread_attr_default;
    pthread_t dispatcher_thread;
    pthread_attr_init(&pthread_attr_default);
    SharedData *shared_data = (SharedData*)malloc(sizeof(SharedData));
    // set attributes of dock queue
    shared_data->dock_queue = dock_queue;
    shared_data->road_queue = road_queue;
    shared_data->num_robots = robot_list_size;
    shared_data->robot_list = robot_list;
    shared_data->charge_cap = charge_cap;
    shared_data->status = SIMULATION_NOT_FINISHED;
    shared_data->strategy = ROUND_ROBIN;
    if(strcmp(strategy, "fcfs") == 0){
        shared_data->strategy = FCFS;
    }
    pthread_create(&dispatcher_thread, &pthread_attr_default, (void *)&run_simulation, (void *)shared_data);
    while(shared_data->status == SIMULATION_NOT_FINISHED){}
    return NORMAL_EXIT;
}