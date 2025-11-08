#include<stdio.h>
#include<unistd.h>
#include<stdlib.h> 
#include<time.h>

typedef struct{
    int id;
    int progress;
    int step;
}Task;
void clear_screen();

const int max_task = 5;

void print_bar(Task task);

const int bar_length = 50;

int main(){
    Task task[max_task];
    srand(time(NULL));
    for(int i=0; i<max_task; i++){
        task[i].id = i+1;
        task[i].progress = 0;
        task[i].step = rand() % 5 + 1;
    }

    int tasks_incomplete = 1;
    while(tasks_incomplete){
        tasks_incomplete = 0;
        clear_screen();
        for(int i=0; i<max_task; i++){
            task[i].progress += task[i].step;
            if(task[i].progress > 100){
                task[i].progress = 100;
            }
            
            else if(task[i].progress < 100){
                tasks_incomplete = 1;
            }
            
            
            print_bar(task[i]);
        }
        sleep(1);
    }
    return 0;
}
void print_bar(Task task){
    int bars_to_print = (task.progress*bar_length)/100;
    printf("Task%d : [", task.id);
   
    for(int i=0; i<bar_length; i++){
    if(i < bars_to_print){
        printf("=");

    }
    else{
        printf(" ");
    }
    }
    printf("] %d%%\n", task.progress);
}
void clear_screen(){
    #ifdef _WIN32
    system("cls");
    #endif
}