/***

Group: Stanley Chow & Puneet Gill

****/


#include "read_info.h"
#include "run_cmd.h"


/*
Function: main

Purpose: The start of the program, which starts with processing command input
			then executes commands, and handles program exit.

Input:
    argc - An integer representing the number of command-line arguments if provided with shell run.

    argv - An array of strings representing command-line arguments if provided with shell run.

Description:
    - Initializes a "cmd_pipe" structure "pipe_cmd" to hold command pipeline information.
    - If there are command-line arguments (argc > 1), it reads and processes them into 'pipe_cmd' using 'read_argv'.
    - Enters a loop to repeatedly execute commands until the exit condition is met.
    - Reads a command line from the user using 'read_cmd_line' and stores it in 'pipe_cmd'.
    - Initializes and executes the command pipeline using 'init_run_cmd'.
    - Clears command data in 'pipe_cmd' for the next iteration with 'flush_data'.
    - Prints a message indicating the program has exited.

Returns:
    0 - Indicates successful program execution.
*/
int main(int argc, char *argv[])
{
  cmd_pipe pipe_cmd; //Create structure instance to hold command information

  if (argc > 1)
    read_argv(&pipe_cmd, argv); //Read commmand line arguments if provided

  while (exit_check(pipe_cmd.full_cmd) != 0) { //Loop untill user inputs 'exit'

    if (pipe_cmd.full_cmd_len != -99)
      read_cmd_line(&pipe_cmd); //Read command line 

    init_run_cmd(&pipe_cmd); //Initialize and executes provided command.

    flush_data(&pipe_cmd); // Clear command structure for next command.
  }

  print("\n\nprogram has exited\n\n\n", 0); // Print a message when user exits shell.

  return 0;
}
