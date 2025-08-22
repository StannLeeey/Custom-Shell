#include "read_info.h"
#include "run_cmd.h"

void initialize_pipes(int* prev_pipe, int* current_pipe) {
    // Create new pipe and store file descriptors
    if (pipe(current_pipe) == -1) {
        perror("pipe");
        exit(1);
    }
}

void redirect_input(const char* input_file) {
    if (input_file[0] != '\0') {
        // Open input file for redirection
        int input_fd = open(input_file, O_RDONLY);
        if (input_fd == -1) {
            perror("open");
            exit(1);
        }
        // Redirect input to file
        if (dup2(input_fd, STDIN_FILENO) == -1) {
            perror("dup2");
            exit(1);
        }
        // Close the file descriptor
        close(input_fd);
    }
}

void redirect_output(const char* output_file) {
    if (output_file[0] != '\0') {
        // Open the output file, create if it doesn't exist, 0644 = permissions
        int output_fd = open(output_file, O_WRONLY | O_CREAT, 0644);
        if (output_fd == -1) {
            perror("open");
            exit(1);
        }
        // Redirect the output to the file
        if (dup2(output_fd, STDOUT_FILENO) == -1) {
            perror("dup2");
            exit(1);
        }
        // Close the file descriptor
        close(output_fd);
    }
}

void execute_command(char** cmd_tokens, int* prev_pipe, int* current_pipe, int cmd_index, cmd_pipe* command) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        // Child process
        // Redirect stdin if a previous command existed
        if (prev_pipe[0] != -1) {
            dup2(prev_pipe[0], STDIN_FILENO);
            close(prev_pipe[0]);
            close(prev_pipe[1]);
        }
        // Redirect input if not the last command
        if (cmd_index < command->cmd_stored - 1) {
            dup2(current_pipe[1], STDOUT_FILENO);
            close(current_pipe[0]);
            close(current_pipe[1]);
        }
        // Input redirections
        if (command->cmd_input_file[0] != '\0') {
            redirect_input(command->cmd_input_file);
        }
        // Output redirection
        if (cmd_index == command->cmd_stored - 1) {
            redirect_output(command->cmd_output_file);
        }
        // Command execution
        if (execve(cmd_tokens[0], cmd_tokens, NULL) == -1) {
            perror("execve");
            exit(1);
        }
    } else {
        // Parent process
        // Close read end of the previous pipe
      command->cmd_input_file[0]= '\0';

      if (prev_pipe[0] != -1) {
            close(prev_pipe[0]);
            close(prev_pipe[1]);
        }
        // Update pipe for the next command
        prev_pipe[0] = current_pipe[0];
        prev_pipe[1] = current_pipe[1];
    }
}

void run_cmd(cmd_pipe* command) {
    // Initialize pipe
    int prev_pipe[2] = {-1, -1};
    
    
    for (int cmd_index = 0; cmd_index < command->cmd_stored; cmd_index++) {
        char** cmd_tokens = command->cmd_list[cmd_index].cmd_token;
        int current_pipe[2] = {-1, -1};

        if (cmd_index < command->cmd_stored - 1) {
            // Create a new pipe if not the last command
            if (pipe(current_pipe) == -1) {
                perror("pipe");
                exit(1);
            }
        }
        // Execute command
        execute_command(cmd_tokens, prev_pipe, current_pipe, cmd_index, command);
    }
    // Close read end of the previous pipe
    if (prev_pipe[0] != -1) {
        close(prev_pipe[0]);
        close(prev_pipe[1]);
    }
    // Wait for child processes
    wait_for_commands(command);



}

void init_run_cmd(cmd_pipe* command){

  //Create dups of the original stdin and stdout to restore after a command is run
  int original_stdout = dup(STDOUT_FILENO);
  int original_stdin = dup(STDIN_FILENO);

  pid_t pid;
  
  // run_background child run the command
  if (command -> run_background == 1){

    pid = fork();
    
    if (pid == -1) {
      perror("fork");
      exit(1);
    }
    
    if (pid == 0){

      // Restore the original stdout

      run_cmd (command);

      dup2(original_stdout, STDOUT_FILENO);
      dup2(original_stdin, STDIN_FILENO);
      
      print("\n\nBackground process  DONE \n\n ", 0);
      print("\nMysh$  ", 0);
      
      exit(0);
    }

    // the main itself run the command;
  }else
    
    run_cmd (command);



  // Close the original stdout duplicate
  close(original_stdout);
  close(original_stdin);

  
  return;


}



void wait_for_commands(cmd_pipe* command) {
    for (int cmd_index = 0; cmd_index < command->cmd_stored; cmd_index++) {
        wait(NULL);
    }
}
