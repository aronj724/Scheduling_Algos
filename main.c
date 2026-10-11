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
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <getopt.h>
#include "robot.h"
#include "dock_queue.h"
#define DEFAULT_CHARGE_CAP 2
#define BADFLAG -1
#define NORMAL_EXIT 0
#define MAX_CHARS_IN_LINE 128


int main(int argc, char **argv){
    /*
    Parsing the command line args "/chargebay filestring -s strategy -q charge_cap"
    */
    int opt;
    char *strategy = "fcfs";
    char *file_str = NULL;
    int charge_cap = DEFAULT_CHARGE_CAP;
    while((opt = getopt(argc, argv, "s:q:")) != -1){
        switch(opt){
            case 's':
                strategy = optarg;
                break;
            case 'q':
                charge_cap = atoi(optarg);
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
        // add the robot to the list
        robot_list[robot_list_size] = rob;
        robot_list_size++;
    }
    fclose(file);
    DockQueue *queue = new_dock_queue();
    push_dock_queue(queue, robot_list[0]);
    push_dock_queue(queue, robot_list[1]);
    push_dock_queue(queue, robot_list[2]);
    print_dock_queue(queue);



    // printf("------------------------------------------------------------------\n");
    // for(int i = 0; i < robot_list_size; i++){
    //     printRobot(robot_list[i]);
    // }
    // printf("------------------------------------------------------------------\n");

    // printf("The file is: %s\nThe strategy is: %s\nThe charge cap is: %d\n",file_str, strategy, charge_cap);
    // printf("The total number of lines in the file is %d\n", robot_list_capacity);
    // set args legs_rr_3.txt -s rr -q 3
    return NORMAL_EXIT;
}