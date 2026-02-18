///////////////////////////////////////////////////////////>
// Main File: my_c_signal_handler.c
// This File: my_div0_handler.c
// Other Files: my_c_signal_handler.c, send_signal.c
// 
// Author: Sahil Mehta
// Email: smehta27@wisc.edu
///////////////////////////////////////////////////////////>
///////////////////////////////////////////////////////////>

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

static int successful_ops = 0; 

void handle_sigfpe(int sig) {
 printf("Error: division by 0 operation was attempted.\n");
 printf("Total number of operations completed successfully: %d\n", successful_ops);
 printf("The program will be terminated.\n");
 exit(0);
}

void handle_sigint(int sig) {
 printf("Total number of operations completed successfully: %d\n", successful_ops);
 printf("The program will be terminated.\n");
 exit(0);
}

void setup_signal_handler(int signal, void (*handler)(int)) {
 struct sigaction sa;
 memset(&sa, 0, sizeof(sa));
 sa.sa_handler = handler;
 if (sigaction(signal, &sa, NULL) == -1) {
 perror("Could not set signal handler");
 exit(1);
 }
}

int main() {
 setup_signal_handler(SIGFPE, handle_sigfpe);
 setup_signal_handler(SIGINT, handle_sigint);

 char input[100];
 int int1, int2;

 while (1) {
 printf("Enter first integer: ");
 fgets(input, 100, stdin);
 int1 = atoi(input);

 printf("Enter second integer: ");
 fgets(input, 100, stdin);
 int2 = atoi(input);

 if (int2 != 0) {
 printf("%d / %d is %d with a remainder of %d\n", int1, int2, int1 / int2, int1 % int2);
 successful_ops++;
 } else {
 raise(SIGFPE);
 }
 }

 return 0;
}
