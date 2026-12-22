#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#define IP_FILTER_MODULE_NAME "ip_filter"
#define IP_FILTER_MODULE_PATH "./bin/" IP_FILTER_MODULE_NAME ".ko"
#define MAC_FILTER_MODULE_NAME "mac_filter"
#define MAC_FILTER_MODULE_PATH "./bin/" MAC_FILTER_MODULE_NAME ".ko"
#define MAX_CMD_LENGTH 256

void make_routine(){
    int ret_make_clean = system("make clean");
    if(ret_make_clean != 0){
        perror("[ERROR] When cleaning!\n");
    }

    FILE *fp = popen("make", "r");
    if(!fp){
        perror("[ERROR] When executing make command!\n");
        exit(1);
    }
    char buffer[256];
    while(fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }
    pclose(fp);
}

int check_module_existence(const char *module_name) { // Returns 1 if module is loaded, 0 if not, -1 on error
    char cmd[MAX_CMD_LENGTH];
    snprintf(cmd, sizeof(cmd), "lsmod | grep '^%s '", module_name);

    FILE *fp = popen(cmd, "r");
    if(fp == NULL) {
        perror("[Error] Failed to run command");
        return -1;
    }

    char buffer[256];
    int found = 0;
    if(fgets(buffer, sizeof(buffer), fp)) {
        found = 1; // Module is loaded
    }

    pclose(fp);
    return found;
}

void insert_ip_filtering_module_string(){
    char ips[512];
    printf("Enter comma separeted IPs to block (e.g. 8.8.8.8,0.0.0.0): ");
    scanf(" %[^\n]", ips);
    //fgets(ips, sizeof(ips), stdin);
    //ips[strcspn(ips, "\n")] = 0; // remove trailing newline

    char cmd[strlen(ips) + 100];
    snprintf(cmd, sizeof(cmd), "make run-ip MODULE=ip_filter IPS=%s", ips);
    
    printf("[INFO] Executing command...\n");
    FILE *fp = popen(cmd, "r");
    if(!fp){
        perror("[Error] when executing command");
        exit(1);
    }

    char buff[256];
    while(fgets(buff, sizeof(buff), fp)) {
        printf("%s", buff);
    }
    pclose(fp);
}

void insert_mac_filtering_module_string(){
    char macs[512];
    printf("Enter comma separeted MACs to block (e.g. 00:1A:2B:3C:4D:5E,FF:EE:DD:CC:BB:AA): ");
    scanf(" %[^\n]", macs);
    //fgets(ips, sizeof(ips), stdin);
    //ips[strcspn(ips, "\n")] = 0; // remove trailing newline

    char cmd[strlen(macs) + 100];
    snprintf(cmd, sizeof(cmd), "make run-mac MODULE=mac_filter MACS=%s", macs);
    
    printf("[INFO] Executing command...\n");
    FILE *fp = popen(cmd, "r");
    if(!fp){
        perror("[Error] when executing command");
        exit(1);
    }

    char buff[256];
    while(fgets(buff, sizeof(buff), fp)) {
        printf("%s", buff);
    }
    pclose(fp);
}

void insert_port_filtering_module_string(){
    char ports[512];
    printf("Enter comma separeted Ports to block (e.g. 80,443,8080): ");
    scanf(" %[^\n]", ports);
    //fgets(ips, sizeof(ips), stdin);
    //ips[strcspn(ips, "\n")] = 0; // remove trailing newline

    char cmd[strlen(ports) + 100];
    snprintf(cmd, sizeof(cmd), "make run-port MODULE=port_filter PORTS=%s", ports);
    
    printf("[INFO] Executing command...\n");
    FILE *fp = popen(cmd, "r");
    if(!fp){
        perror("[Error] when executing command");
        exit(1);
    }

    char buff[256];
    while(fgets(buff, sizeof(buff), fp)) {
        printf("%s", buff);
    }
    pclose(fp);
}

void insert_ip_filtering_module_file(){
    char file_path[256];
    printf("Enter the path to the file containing IPs: ");
    scanf(" %255s", file_path);

    char cmd[strlen(file_path) + 100];
    snprintf(cmd, sizeof(cmd), "make run-ip MODULE=ip_filter IP_FILE=%s", file_path);
    
    printf("[INFO] Executing command...\n");
    FILE *fp = popen(cmd, "r");
    if(!fp){
        perror("[Error] when executing command");
        exit(1);
    }

    char buff[256];
    while(fgets(buff, sizeof(buff), fp)) {
        printf("%s", buff);
    }
    pclose(fp);
}

void insert_mac_filtering_module_file(){
    char file_path[256];
    printf("Enter the path to the file containing MACs: ");
    scanf(" %255s", file_path);

    char cmd[strlen(file_path) + 100];
    snprintf(cmd, sizeof(cmd), "make run-mac MODULE=mac_filter MAC_FILE=%s", file_path);
    
    printf("[INFO] Executing command...\n");
    FILE *fp = popen(cmd, "r");
    if(!fp){
        perror("[Error] when executing command");
        exit(1);
    }

    char buff[256];
    while(fgets(buff, sizeof(buff), fp)) {
        printf("%s", buff);
    }
    pclose(fp);
}

void insert_port_filtering_module_file(){
    char file_path[256];
    printf("Enter the path to the file containing Ports: ");
    scanf(" %255s", file_path);

    char cmd[strlen(file_path) + 100];
    snprintf(cmd, sizeof(cmd), "make run-port MODULE=port_filter PORT_FILE=%s", file_path);
    
    printf("[INFO] Executing command...\n");
    FILE *fp = popen(cmd, "r");
    if(!fp){
        perror("[Error] when executing command");
        exit(1);
    }

    char buff[256];
    while(fgets(buff, sizeof(buff), fp)) {
        printf("%s", buff);
    }
    pclose(fp);
}

void remove_ip_filtering_module(){
    if(check_module_existence(IP_FILTER_MODULE_NAME) == 0) {
        printf("[INFO] Module %s is not loaded.\n", IP_FILTER_MODULE_NAME);
        return;
    }

    FILE *fp = popen("make remove MODULE=ip_filter", "r");
    if(!fp){
        perror("[Error] When opening file to remove module");
        exit(1);
    }

    char buffer[256];
    while(fgets(buffer, sizeof(buffer), fp)) {
        printf("%s", buffer);
    }
    pclose(fp);
    printf("[INFO] IP filtering module removed.\n");
}

void remove_mac_filtering_module(){
    if(check_module_existence(MAC_FILTER_MODULE_NAME) == 0) {
        printf("[INFO] Module %s is not loaded.\n", MAC_FILTER_MODULE_NAME);
        return;
    }

    FILE *fp = popen("make remove MODULE=mac_filter", "r");
    if(!fp){
        perror("[Error] When opening file to remove module");
        exit(1);
    }

    char buffer[256];
    while(fgets(buffer, sizeof(buffer), fp)) {
        printf("%s", buffer);
    }
    pclose(fp);
    printf("[INFO] MAC filtering module removed.\n");
}


void remove_port_filtering_module(){
    if(check_module_existence("port_filter") == 0) {
        printf("[INFO] Module port_filter is not loaded.\n");
        return;
    }

    FILE *fp = popen("make remove MODULE=port_filter", "r");
    if(!fp){
        perror("[Error] When opening file to remove module");
        exit(1);
    }

    char buffer[256];
    while(fgets(buffer, sizeof(buffer), fp)) {
        printf("%s", buffer);
    }
    pclose(fp);
    printf("[INFO] Port filtering module removed.\n");
}

void view_module_logs_ip() {
    printf("\n==== Kernel logs viewer====\n");
    FILE *fp = popen("cat logs/ip_filter.log", "r");
    if(!fp) {
        perror("[ERROR] When opening logger script!\n");
        exit(1);
    } 

    char line[512];
    while(fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }
    pclose(fp);
    printf("\n==== End of logs ====\n");
}

void view_module_logs_mac() {
    printf("\n==== Kernel logs viewer====\n");
    FILE *fp = popen("cat logs/mac_filter.log", "r");
    if(!fp) {
        perror("[ERROR] When opening logger script!\n");
        exit(1);
    } 

    char line[512];
    while(fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }
    pclose(fp);
    printf("\n==== End of logs ====\n");
}

void view_module_logs_port() {
    printf("\n==== Kernel logs viewer====\n");
    FILE *fp = popen("cat logs/port_filter.log", "r");
    if(!fp) {
        perror("[ERROR] When opening logger script!\n");
        exit(1);
    } 

    char line[512];
    while(fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }
    pclose(fp);
    printf("\n==== End of logs ====\n");
}

void update_module_logs(){
    printf("[INFO] Updating kernel logs...\n");
    int ret_chmod = system("chmod +x lib/logger.sh");
    if(ret_chmod != 0){
        perror("[ERROR] when making logger script executable!\n");
        return;
    }

    int ret_exec = system("./lib/logger.sh");
    if(ret_exec != 0){
        perror("[ERROR] While executing the logger script\n");
        return;
    }
    printf("[SUCCESS] Kernel logs updated!\n");
}

void clean_logs(){
    printf("[INFO] Clearing kernel logs...\n");
    int ret = system("rm logs/ip_filter.log");
    if(ret != 0) {
        perror("[Error] When clearing ip logs");
    } else {
        printf("[SUCCESS] Kernel logs cleared.\n");
    }
    
    ret = system("rm logs/mac_filter.log");
    if(ret != 0) {
        perror("[Error] When clearing mac logs");
    } else {
        printf("[SUCCESS] Kernel logs cleared.\n");
    }

    ret = system("rm logs/port_filter.log");
    if(ret != 0) {
        perror("[Error] When clearing port logs");
    } else {
        printf("[SUCCESS] Kernel logs cleared.\n");
    }
}

void show_menu() {
    printf("\n=== IP Filter Control Menu ===\n");
    printf("1. Insert module\n");
    printf("2. Remove module\n");
    printf("3. View module logs\n");
    printf("4. Update module logs\n"); 
    printf("5. Clear kernel logs\n");
    printf("6. Exit\n");
    printf("Choose an option: ");
}

void insertion_menu_ip(){
    printf("\n=== Insertion Menu IP filter ===\n");
    printf("1. Insert string IPs\n");
    printf("2. Insert file IPs\n");
    printf("5. Back to previous menu\n");
    printf("Choose an option: ");
}

void insertion_menu_mac(){
    printf("\n=== Insertion Menu MAC filter ===\n");
    printf("1. Insert string MACs\n");
    printf("2. Insert file MACs\n");
    printf("5. Back to previous menu\n");
    printf("Choose an option: ");
}

void insertion_menu_port(){
    printf("\n=== Insertion Menu Port filter ===\n");
    printf("1. Insert string Ports\n");
    printf("2. Insert file Ports\n");
    printf("5. Back to previous menu\n");
    printf("Choose an option: ");
}

void isertion_menu(){
    printf("\n=== Insertion Menu ===\n");
    printf("1. Insert IP address filter\n");
    printf("2. Insert MAC address filter\n");
    printf("3. Insert Port filter\n");
    printf("5. Back to main menu\n");
    printf("Choose an option: ");
}

void remove_module_menu(){
    printf("\n=== Removal Menu ===\n");
    printf("1. Remove IP address filter\n");
    printf("2. Remove MAC address filter\n");
    printf("3. Remove Port filter\n");
    printf("5. Back to main menu\n");
    printf("Choose an option: ");
}


void choose_log_menu(){
    printf("\n=== Choose Logs ===\n");
    printf("1. View ip_filter logs\n");
    printf("2. View mac_filter logs\n");
    printf("3. View port_filter logs\n");
    printf("5. Back to previous menu\n");
    printf("Choose an option: ");
}

void handle_insertion_choice_ip() {
    int insert_choice;
    if(check_module_existence(IP_FILTER_MODULE_NAME) == 1) {
        printf("[INFO] Module %s is already loaded.\n", IP_FILTER_MODULE_NAME);
       return;
    }
    while(1){
        insertion_menu_ip();
        if(scanf("%d", &insert_choice) != 1) {
            printf("[Error] Invalid input. Please enter a number.\n");
            while(getchar() != '\n'); // Clear the input buffer
            continue;
        }
        
        switch (insert_choice) {
            case 1:
                system("clear");
                insert_ip_filtering_module_string();
                break;
            case 2:
                system("clear");
                insert_ip_filtering_module_file();
                break;
            case 5:
                printf("[INFO] Returning to main menu.\n");
                system("clear");
                return;
            default:
                printf("[Error] Invalid choice. Please try again.\n");
        }
    }
}

void handle_insertion_choice_mac() {
    int insert_choice;
    if(check_module_existence(MAC_FILTER_MODULE_NAME) == 1) {
        printf("[INFO] Module %s is already loaded.\n", MAC_FILTER_MODULE_NAME);
       return;
    }
    while(1){
        insertion_menu_mac();
        if(scanf("%d", &insert_choice) != 1) {
            printf("[Error] Invalid input. Please enter a number.\n");
            while(getchar() != '\n'); // Clear the input buffer
            continue;
        }
        
        switch (insert_choice) {
            case 1:
                system("clear");
                insert_mac_filtering_module_string();
                break;
            case 2:
                system("clear");
                insert_mac_filtering_module_file();
                break;
            case 5:
                printf("[INFO] Returning to previous menu.\n");
                system("clear");
                return;
            default:
                printf("[Error] Invalid choice. Please try again.\n");
        }
    }
}

void handle_insertion_choice_port(){
    int insert_choice;
    while(1){
        insertion_menu_port();
        if(scanf("%d", &insert_choice) != 1) {
            printf("[Error] Invalid input. Please enter a number.\n");
            while(getchar() != '\n'); // Clear the input buffer
            continue;
        }
        
        switch (insert_choice) {
            case 1:
                system("clear");
                insert_port_filtering_module_string();
                break;
            case 2:
                system("clear");
                insert_port_filtering_module_file();
                break;
            case 5:
                printf("[INFO] Returning to previous menu.\n");
                system("clear");
                return;
            default:
                printf("[Error] Invalid choice. Please try again.\n");
        }
    }
}

void handle_insertion_choice(){
    int insert_choice;
    while(1){
        isertion_menu();
        if(scanf("%d", &insert_choice) != 1) {
            printf("[Error] Invalid input. Please enter a number.\n");
            while(getchar() != '\n'); // Clear the input buffer
            continue;
        }
        
        switch (insert_choice) {
            case 1:
                system("clear");
                handle_insertion_choice_ip();
                break;
            case 2:
                system("clear");
                handle_insertion_choice_mac();
                break;
            case 3:
                system("clear");
                handle_insertion_choice_port();
                break;
            case 5:
                printf("[INFO] Returning to main menu.\n");
                system("clear");
                return;
            default:
                printf("[Error] Invalid choice. Please try again.\n");
        }
    }
}

void handle_removal_choice(){
    int remove_choice;
    while(1){
        remove_module_menu();
        if(scanf("%d", &remove_choice) != 1) {
            printf("[Error] Invalid input. Please enter a number.\n");
            while(getchar() != '\n'); // Clear the input buffer
            continue;
        }
        
        switch (remove_choice) {
            case 1:
                system("clear");
                remove_ip_filtering_module();
                break;
            case 2:
                system("clear");
                remove_mac_filtering_module();
                break;
            case 3:
                system("clear");
                remove_port_filtering_module();
                break;
            case 5:
                printf("[INFO] Returning to main menu.\n");
                system("clear");
                return;
            default:
                printf("[Error] Invalid choice. Please try again.\n");
        }
    }
}

void handle_log_choice(){
    int log_choice;
    while(1){
        choose_log_menu();
        if(scanf("%d", &log_choice) != 1) {
            printf("[Error] Invalid input. Please enter a number.\n");
            while(getchar() != '\n'); // Clear the input buffer
            continue;
        }
        
        switch (log_choice) {
            case 1:
                system("clear");
                view_module_logs_ip();
                break;
            case 2:
                system("clear");
                view_module_logs_mac();
                break;
            case 3:
                system("clear");
                view_module_logs_port();
                break;
            case 5:
                printf("[INFO] Returning to main menu.\n");
                system("clear");
                return;
            default:
                printf("[Error] Invalid choice. Please try again.\n");
        }
    }
}

int main(){
    if(getuid() == 0){
        int main_choice;
        while(1){
            show_menu();
            if(scanf("%d", &main_choice) != 1) {
                printf("[Error] Invalid input. Please enter a number.\n");
                while(getchar() != '\n'); // Clear the input buffer
                continue;
            }

            switch (main_choice) {
                case 1:
                    system("clear");
                    make_routine();
                    handle_insertion_choice();
                    break;
                case 2:
                    system("clear");
                    handle_removal_choice();
                    break;
                case 3:
                    system("clear");
                    handle_log_choice();
                    break;
                case 4:
                    system("clear");
                    update_module_logs();
                    break;
                case 5:
                    system("clear");
                    clean_logs();
                    break;
                case 6:
                    printf("[INFO] Exiting...\n");
                    return 0;
                default:
                    printf("[Error] Invalid choice. Please try again.\n");
            }
        }
    }else{
        fprintf(stderr, "[ERROR] This tool must be run as root.\n");
        exit(EXIT_FAILURE);
    }
}
