#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>


#define IP_FILTER_MODULE_NAME "ip_filter"
#define IP_FILTER_MODULE_PATH "./bin/" IP_FILTER_MODULE_NAME ".ko"
#define MAX_CMD_LENGTH 256

void make_routine();
int check_module_existence(const char *module_name);
void insert_ip_filtering_module_string();
void insert_ip_filtering_module_file();
void remove_ip_filtering_module();
void view_module_logs();
void clean_logs();
void show_menu();
void insertion_menu();
void handle_insertion_choice();
int main();

#endif