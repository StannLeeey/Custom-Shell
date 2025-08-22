#ifndef RUN_CMD_H
#define RUN_CMD_H


#include <stdio.h>
#include <fcntl.h>
#include "read_info.h"



/*
Function: Initialize Pipes

Input:
          prev_pipe - An array representing the previous pipe.
          current_pipe - An array representing the current pipe.

Goal: Set default values for pipes.
*/
void initialize_pipes(int* prev_pipe, int* current_pipe);


/*
Function: Redirect Input

Input:
          input_file - The name of the input file to redirect from.

Goal: Redirect input to be read from a file.
*/

void redirect_input(const char* input_file);


/*
Function: Redirect Output

Input:
          output_file - The name of the output file to redirect to.

Goal: Redirect output to be written to an output file.
*/

void redirect_output(const char* output_file);

/*
Function: Execute Command

Input:
          cmd_tokens - An array of command tokens.
          prev_pipe - An array representing the previous pipe.
          current_pipe - An array representing the current pipe.
          cmd_index - The index of the command.
          command - A structure containing command information.

Goal: Execute the command, handling input and output redirection if needed.
*/

void execute_command(char** cmd_tokens, int* prev_pipe, int* current_pipe, int cmd_index, cmd_pipe* command);


/*
Function: Wait for Commands

Input:
          command - A structure containing command information.

Goal: Wait for all child processes to complete.
*/

void wait_for_commands(cmd_pipe* command);

/*
Function: Run Command

Input:
          command - A structure containing command information.

Goal: Initialize pipes and start the execution of a series of commands.
*/

void run_cmd(cmd_pipe* command);

/*
Function: init__Run Command

Input:
          command - A structure containing command information.

Goal: depend on wheather a child call run_cmd or the main.
      if run at background a child will call run_cmd
      else
      the main.
*/

void init_run_cmd(cmd_pipe* command);


#endif
