#include<stdio.h>
#include<time.h>
#include<unistd.h>
#include<stdlib.h>

int input_format();
int input_time(char*, int );
int input_date(char *);
void clear_screen();

int main(){
    char time[50];
    char date[100];
    int format = input_format();
    while(1){
        input_time(time , format);
        input_date(date);
        clear_screen();
        printf("\nThe current time is: %s", time);
        printf("\nDate is: %s", date);
        sleep(1);
    }
    return 0;
    
}

void clear_screen(){
    #ifdef _WIN32
    system("cls");
    #endif
}

int input_format(){
    int format;
    int option;
    printf("\nChoose one option:");
    printf("\n1. 12 hour format: ");
    printf("\n2. 24 hour format: ");
    printf("\nEnter your option : ");
    scanf("%d", &option);
    return format;
}

int input_date(char *buffer){
    time_t raw_time;
    struct tm *current_time;
    time(&raw_time);
    current_time = localtime(&raw_time);
    strftime(buffer, 100, "%A %B %d %Y", current_time);
}

int input_time(char* buffer, int format){
    time_t raw_time;
    struct tm *current_time;
    time(&raw_time);
    current_time = localtime(&raw_time);
    if(format == 1){
        strftime(buffer, 50, "%H:%M:%S" , current_time);
    }
    else{
        strftime(buffer, 50, "%I:%M:%S %p" , current_time);
    }
}