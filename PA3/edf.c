/*******************************************************************************
* Filename : edf.c
* Author : Justin Synnott
* Date : 3/7
* Description : Earliest Deadline First Scheduling Algorithm
* Pledge : I pledge my honor that I have abided by the Stevens Honor System
******************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct process{
  int pid;
  int CPU_time;
  int period;
  int start;
  int deadline;
  int CPU_left;
  int waiting_time;
  bool running;
  bool preempted;
  int creation_number;
};

int gcd(int a, int b){
  if(b == 0)
    return a;
  return gcd(b, a % b);
}

int lcm(struct process* p_list, int num_p){
  int product = p_list[0].period;
  for(int i = 0; i < num_p; i++)
    product = (product * p_list[i].period) / gcd(product, p_list[i].period);
  return product;
}

void priority_list(struct process* p_list, int num_p){
  
  int time = 0;
  int MaxTime = lcm(p_list, num_p);
  int processes_created = 0;
  
  while(time < MaxTime){
    
    //printf("TIME IS %d, PROCESS IS %d, CPU LEFT %d, DEADLINE @ %d AND START @ %d\n", time, p_list[0].pid, p_list[0].CPU_left, p_list[0].deadline, p_list[0].start);
    
    
    /******************************
           Check preemption
    ******************************/
    
    int preemption_num = -1;
    if(time != 0){
      for(int i = 1; i < num_p; i++){
        if(p_list[0].running && time == p_list[i].start && p_list[0].deadline > p_list[i].deadline){
          preemption_num = p_list[0].pid;
          p_list[0].preempted = true;
          break;
        }
      }
    }
    
    
    /***********************************
        Check for process creation
    ***********************************/
    
    bool new_process = false;
    for(int i = 0; i < num_p; i++){
      if(time == p_list[i].start){
        new_process = true;
        processes_created++;
        p_list[i].creation_number += processes_created;
      }
    }
    
    /**********************************
            Print out processes
    **********************************/

    
    for(int i = 0; i < num_p; i++){
      for(int j = i+1; j < num_p; j++){
        if(p_list[i].start > p_list[j].start){
          struct process temp = p_list[i];
          p_list[i] = p_list[j];
          p_list[j] = temp;
        }
      }
    }
    
    if(new_process){
      printf("%d: processes (oldest first):", time);
      for(int i = 0; i < num_p; i++){
        if(time >= p_list[i].start)
          printf(" %d (%d ms)", p_list[i].pid, p_list[i].CPU_left);
      }
      printf("\n");
    }
    
    /**********************************************************
        Sorts by deadline
    **********************************************************/
    

    for(int i = 0; i < num_p; i++){
      for(int j = i+1; j < num_p; j++){
        if((p_list[i].deadline > p_list[j].deadline && time >= p_list[j].start) ||
           (time < p_list[i].start && time >= p_list[j].start)) {
          struct process temp = p_list[i];
          p_list[i] = p_list[j];
          p_list[j] = temp;
        }
      }
    }
    
    /**************************************
              Print preemptions
    **************************************/
    
    if(preemption_num != -1)
      printf("%d: process %d preempted!\n", time, preemption_num);
    
    /***********************************
            Print out for start
    ***********************************/
    
    if((time >= p_list[0].start && p_list[0].CPU_left == p_list[0].CPU_time) || p_list[0].preempted){
      printf("%d: process %d starts\n", time, p_list[0].pid);
      p_list[0].running = true;
      p_list[0].preempted = false;
    }
    
    /************************************
          Checks if deadline missed
    ************************************/
    
    
    for(int i = 0; i < num_p; i++){
      if(time == p_list[i].deadline && p_list[i].CPU_left != 0){
        p_list[i].deadline += p_list[i].period;
        p_list[i].preempted = true;
        printf("%d: process %d missed deadline (%d ms left), new deadline is %d\n", time, p_list[i].pid, p_list[i].CPU_left, p_list[i].deadline); 
      }
    }
    
    /**********************************
              Increment time
    **********************************/
    
    time++;
    
    if(p_list[0].running)
      p_list[0].CPU_left--;
    
    
    
    /*********************************
             Print for end
    *********************************/
    
    if(p_list[0].CPU_left == 0){
      printf("%d: process %d ends\n", time, p_list[0].pid);
      p_list[0].running = false;
      p_list[0].start = p_list[0].deadline;
      p_list[0].deadline += p_list[0].period;
      p_list[0].CPU_left = p_list[0].CPU_time;
    }
    
    /**********************************
              Waiting Times
    **********************************/
    
    for(int i = 0; i < num_p; i++){
      if((time > p_list[i].start && p_list[i].CPU_left == p_list[i].CPU_time) || p_list[i].preempted)
        p_list[i].waiting_time++;
    }
    
  }
  
  printf("%d: Max Time reached\n", time);
  
  int sum_waiting_times = 0;
  for(int i = 0; i < num_p; i++)
    sum_waiting_times += p_list[i].waiting_time;
  printf("Sum of all waiting times: %d\n", sum_waiting_times);
  
  printf("Number of processes created: %d\n", processes_created);
  
  double avg_wait_time;
  if(processes_created == 0)
    avg_wait_time = 0;
  else avg_wait_time = (double)sum_waiting_times / processes_created;
  printf("Average Waiting Time: %.2lf\n", avg_wait_time); 
        
}

int main(){
  
  int num_processes;
  
  printf("Enter the number of processes to schedule: ");
  scanf("%d", &num_processes);
  
  struct process* process_list = (struct process*)malloc(num_processes * sizeof(struct process));
  
  //Loops for every process allowing CPU time and period to be entered
  for(int i = 0; i < num_processes; i++){
    process_list[i].pid = i+1;
    printf("Enter the CPU time of process %d: ", i+1);
    scanf("%d", &process_list[i].CPU_time);
    printf("Enter the period of process %d: ", i+1);
    scanf("%d", &process_list[i].period);
    process_list[i].start = 0;
    process_list[i].deadline = process_list[i].period;
    process_list[i].CPU_left = process_list[i].CPU_time;
    process_list[i].running = false;
    process_list[i].preempted = false;
    process_list[i].creation_number = i+1;
  }
  
  priority_list(process_list, num_processes);
  
  free(process_list);
  
  return 0;
  
}


