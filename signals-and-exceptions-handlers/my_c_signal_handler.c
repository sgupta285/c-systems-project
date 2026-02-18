///////////////////////////////////////////////////////////>
// Main File: my_c_signal_handler.c
// This File: my_c_signal_handler.c
// Other Files: my_div0_handler, send_signal.c
// 
// Author: Sahil Mehta
// Email: smehta27@wisc.edu
///////////////////////////////////////////////////////////>
///////////////////////////////////////////////////////////>

#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

static int alarm_seconds = 5; 
static int sigusr1_count = 0; 

void handle_alarm(int sig) {
 time_t curr_time;
 time(&curr_time); 
 printf("PID: %d CURRENT TIME: %s", getpid(), ctime(&curr_time));

 alarm(alarm_seconds); 
}

void handle_sigusr1(int sig) {
 sigusr1_count++;
 printf("SIGUSR1 handled and counted!\n");
}

void handle_sigint(int sig) {
 printf("SIGINT handled.\nSIGUSR1 was handled %d times. Exiting...\n", sigusr1_count);
 exit(0); 
}

int main() {
 struct sigaction act;

 memset(&act, 0, sizeof(act));
 act.sa_handler = handle_alarm;
 if (sigaction(SIGALRM, &act, NULL) < 0) {
 perror("sigaction");
 return 1;
 }

 alarm(alarm_seconds);

 memset(&act, 0, sizeof(act));
 act.sa_handler = handle_sigusr1;
 if (sigaction(SIGUSR1, &act, NULL) < 0) {
 perror("sigaction");
 return 1;
 }

 memset(&act, 0, sizeof(act));
 act.sa_handler = handle_sigint;
 if (sigaction(SIGINT, &act, NULL) < 0) {
 perror("sigaction");
 return 1;
 }

 printf("PID and time print every %d seconds.\nCtrl-C to end the program.\n", alarm_seconds);

 while (1) {
 }

 return 0;
}
