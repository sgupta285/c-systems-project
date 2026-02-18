///////////////////////////////////////////////////////////>
// Main File: my_c_signal_handler.c
// This File: send_signal.c
// Other Files: my_div0_handler, my_c_signal_handler.c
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

int main(int argc, char *argv[]) {
 if (argc != 3) {
 printf("Usage: send_signal <signal type> <pid>\n");
 return 1;
 }

 int pid = atoi(argv[2]);
 if (strcmp(argv[1], "-i") == 0) {
 kill(pid, SIGINT);
 } else if (strcmp(argv[1], "-u") == 0) {
 kill(pid, SIGUSR1);
 } else {
 printf("Invalid signal type. Use -i for SIGINT or -u for SIGUSR1.\n");
 return 1;
 }

 return 0;
}
