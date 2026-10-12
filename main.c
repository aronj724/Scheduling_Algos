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
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <getopt.h>
#include <pthread.h>
#include "robot.h"
#include "dock_queue.h"
#include "road_queue.h"
#define DEFAULT_CHARGE_CAP 3
#define BADFLAG -1
#define NORMAL_EXIT 0
#define MAX_CHARS_IN_LINE 128

typedef struct SharedData {
    RoadQueue *road_queue;
    DockQueue *dock_queue;
    Robot **robot_list;
    int charge_cap;
    int num_robots;
    int finished;
    
} SharedData;

void *run_simulation(void *data){
    SharedData *shared_data = (SharedData*)data;
    DockQueue *dock_queue = shared_data->dock_queue;
    RoadQueue *road_queue =  shared_data->road_queue;
    int num_robots = shared_data->num_robots;
    Robot **robot_list = shared_data->robot_list;
    int time_elapsed = 0;
    
    // push all the robots to the dock queue and make the robot list filed with null values this will become the completed list 
    for(int i = 0; i < num_robots; i++){
        push_dock_queue(dock_queue,robot_list[i]);
        robot_list[i] = NULL;
    }
    Robot **completed_list = robot_list;
    int size_completed_list = 0;
    // round robin should run until both queues become empty
    Robot *charging_dock = NULL;
    while(dock_queue->size != 0 || road_queue->size != 0){
        // print_dock_queue(dock_queue);
        // print_road_queue(road_queue);
        charging_dock = pop_dock_queue(dock_queue);
        // if(charging_dock != NULL){
        //     printRobot(charging_dock);
        // }
        // maximum charge cap iterations
        for(int i = 0; i < shared_data->charge_cap; i++){
            time_elapsed++;
            decrement(road_queue, dock_queue);
            if(charging_dock != NULL){
                charging_dock->remaining_time_in_current_leg--;
                charging_dock->charged_minutes++;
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
                printf("R%d: charged minutes = %d, delivery minutes = %d, time elapsed = %d, departs on delivery\n", charging_dock->robotID, charging_dock->charged_minutes, charging_dock->delivery_minutes, time_elapsed);
                if(charging_dock->current_leg >= charging_dock->legs_count){
                    completed_list[size_completed_list] = charging_dock;
                }
                else{
                    charging_dock->remaining_time_in_current_leg = charging_dock->remaing_legs[charging_dock->current_leg];
                    push_road_queue(road_queue, charging_dock);
                }
            }
            else{
                printf("R%d: charged minutes = %d, delivery minutes = %d, time elapsed = %d, charge cap reached\n", charging_dock->robotID, charging_dock->charged_minutes, charging_dock->delivery_minutes, time_elapsed);
                push_dock_queue(dock_queue, charging_dock);
            }
        }
        // print_dock_queue(dock_queue);
        // print_road_queue(road_queue);
        // if(charging_dock != NULL){
        //     printRobot(charging_dock);
        // }
        
        
    }


    shared_data->finished = 1;
    pthread_exit(0);

}

int main(int argc, char **argv){
    /*
    Parsing the command line args "/chargebay filestring -s strategy -q charge_cap"
    */
    int opt;
    char *strategy = "fcfs";
    char *file_str = NULL;
    int charge_cap = DEFAULT_CHARGE_CAP;
    printf("This is it %d.\n", charge_cap);
    while((opt = getopt(argc, argv, "s:q:")) != -1){
        printf("This is t %d.\n", charge_cap);
        switch(opt){
            case 's':
                printf("This is it: %d", charge_cap);
                strategy = optarg;
                break;
            case 'q':
                charge_cap = atoi(optarg);
                printf("This is it: %d", charge_cap);
                break;
            default:
                printf("Invalid argument");
                exit(NORMAL_EXIT);
        }
    }
    int idx = optind;
    if(idx < argc){
        file_str = argv[idx];
    }
    /*
    Error checking the parsed arguments: make sure the file can be opened and make sure q>0 
    */
    FILE *file = fopen(file_str, "r");
    if (file == NULL){
        printf("Unable to open <<%s>>\n", file_str);
        exit(NORMAL_EXIT);
    }
    if (charge_cap <= 0){
        printf("Charge cap must be a number and bigger than 0\n");
        exit(NORMAL_EXIT);
    }

    /*
    Iterate through file to see how many line there are then Parse the file  and create robots and add to the robot list
    */
    int robot_list_capacity = 0;
    char line_buffer[MAX_CHARS_IN_LINE] = "";
    // check how many lines there are in the file for array memory allocation
    while (fgets(line_buffer, sizeof(line_buffer), file) != NULL){
        robot_list_capacity +=1;
    }
    fclose(file);
    
    file = fopen(file_str, "r");
    Robot **robot_list = malloc(sizeof(Robot*)*robot_list_capacity);
    int robot_list_size = 0;
    while (fgets(line_buffer, sizeof(line_buffer), file) != NULL){
        line_buffer[strlen(line_buffer)] = '\0';
        // create copy of buffer so we can tokenize the buffer twice
        char line_buffer_copy[strlen(line_buffer)+1];
        strncpy(line_buffer_copy, line_buffer, strlen(line_buffer));
        line_buffer[strlen(line_buffer)] = '\0';
        Robot *rob = (Robot*)malloc(sizeof(Robot));
        rob->robotID = robot_list_size;
        rob->charged_minutes = 0;
        rob->delivery_minutes = 0;
        rob->shift_time = 0;
        rob->current_leg = 0;
        // create the legs int array from each line
        int number_legs_capacity = 0;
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
        int number_legs = 0;
        char *new_token = strtok(line_buffer_copy, " ");
        int leg = -1;
        while(new_token != NULL){
            leg = atoi(new_token);
            if(leg <= 0){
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
    DockQueue *dock_queue = new_dock_queue();
    RoadQueue *road_queue = new_road_queue();

    pthread_attr_t pthread_attr_default;
    pthread_t dispatcher_thread;
    pthread_attr_init(&pthread_attr_default);
    SharedData *shared_data = (SharedData*)malloc(sizeof(SharedData));
    shared_data->dock_queue = dock_queue;
    shared_data->road_queue = road_queue;
    shared_data->num_robots = robot_list_size;
    shared_data->robot_list = robot_list;
    shared_data->charge_cap = charge_cap;
    shared_data->finished = 0;
    if(pthread_create(&dispatcher_thread, &pthread_attr_default, (void *)&run_simulation, (void *)shared_data)){

    }
    while(shared_data->finished == 0){

    }
    printf("Here\n");

    // push_road_queue(road_queue, robot_list[0]);
    // push_road_queue(road_queue, robot_list[1]);
    // push_road_queue(road_queue, robot_list[2]);
    // print_road_queue(road_queue);
    // printf("-----------------------------------After Inserting-----------------------------------\n");
    // decrement(road_queue, dock_queue);
    // print_road_queue(road_queue);
    // printf("-----------------------------------After Inserting-----------------------------------\n");
    // print_dock_queue(dock_queue);
    // printf("-----------------------------------After Inserting-----------------------------------\n");
    // printf("-----------------------------------After Inserting-----------------------------------\n");
    // push_dock_queue(queue, robot_list[0]);
    // push_dock_queue(queue, robot_list[1]);
    // push_dock_queue(queue, robot_list[2]);
    // print_dock_queue(queue);
    // printf("-----------------------------------After Removing-----------------------------------\n");
    // Robot *rob = NULL;
    // rob = pop_dock_queue(queue);
    // print_dock_queue(queue);
    // printf("-----------------------------------After Removing-----------------------------------\n");
    // rob = pop_dock_queue(queue);
    // print_dock_queue(queue);
    // printf("-----------------------------------After Removing-----------------------------------\n");
    // rob = pop_dock_queue(queue);
    // print_dock_queue(queue);
    // printf("-----------------------------------After Removing-----------------------------------\n");
    // rob = pop_dock_queue(queue);
    // print_dock_queue(queue);
    // printf("-----------------------------------After Removing-----------------------------------\n");
    // printf("------------------------------------------------------------------\n");
    // for(int i = 0; i < robot_list_size; i++){
    //     printRobot(robot_list[i]);
    // }
    // printf("------------------------------------------------------------------\n");

    printf("The file is: %s\nThe strategy is: %s\nThe charge cap is: %d\n",file_str, strategy, charge_cap);
    // printf("The total number of lines in the file is %d\n", robot_list_capacity);
    // set args legs_rr_3.txt -s rr -q 3
    return NORMAL_EXIT;
}