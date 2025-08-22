#include "read_info.h"
#include <fcntl.h>


void print (char *line, int print_len){

  char* curr = line;

  if (print_len == 0){

    while (*curr++);

    // curr - line - 1 = size of the String
    write(STANDARD_OUTPUT, line, curr - line - 1);

  }else{

    write(STANDARD_OUTPUT, line, print_len);
  }

  return;
}

void read_argv(cmd_pipe *command, char *argv[]){

  int cmd_index = 0;
  int sign_indicator = 0;
  char** argv_ptr = argv;
  

  // if found '&' swich the value back to 1
  command -> run_background = 0;

  //read pass the *argv[0]
  *argv_ptr++;

  //reads each string and stores them in correct member in a struct 
  while (*argv_ptr != NULL){
      
      if (**argv_ptr == '<' || **argv_ptr == '>'  || **argv_ptr == '|'  || **argv_ptr == '&')
	  
	  sign_indicator = 1;
      
      else
	  copy_string(*argv_ptr, command->cmd_list[cmd_index].file_path);
      
      
      argv_ptr = read_argv_info(argv_ptr, command, cmd_index);   
      
      while (*argv_ptr != NULL && **argv_ptr == pipe_)
	  *argv_ptr++;
      

      if (sign_indicator == 0)
	  cmd_index++;
      
    sign_indicator = 0;
    
  }

  //each run above indicates number of command and it is stored in cmd_stored
  command -> cmd_stored = cmd_index;

  //set command length as -99 indicated no need to read another commandline at first
  command -> full_cmd_len = -99;

  return;

}

char** read_argv_info(char** argv_ptr, cmd_pipe *command, int cmd_index){
  
  char redire;
  int token_index = 0;
  
  while (*argv_ptr != NULL && **argv_ptr != pipe_){

    // store redire file name
    if (**argv_ptr == '<' || **argv_ptr == '>') {
      
      redire = **argv_ptr;
       
      *argv_ptr++;
	
      copy_string(*argv_ptr, (redire == '<') ? command -> cmd_input_file : command -> cmd_output_file);
	
    // set found '&' at the command line
    }else if (**argv_ptr == '&'){
       
      command -> run_background = 1;
      
    // stores command and flags
    }else{
       
      command -> cmd_list[cmd_index].cmd_token[token_index] = *argv_ptr;
      //printf("*argv_ptr: %s\n", *argv_ptr);
      token_index++;
    }
    
    *argv_ptr++;
  }

  //each run above indicates number of token and it is stored in token_num
  command -> cmd_list[cmd_index].token_num = token_index;

  command -> cmd_list[cmd_index].cmd_token[token_index] = NULL;

  return argv_ptr;
   
}
void read_cmd_line(cmd_pipe * command){

//  print("\nMysh$  ", 0);

  //read cmd line
    // command -> full_cmd_len = read (STANDARD_INPUT, command -> full_cmd, CMD_MAXLEN);

  //set the last index to NULL
  command -> full_cmd[command -> full_cmd_len - 1] = '\0';


  if (command -> full_cmd_len > 1){

      command -> cmd_stored = read_file_path(command -> cmd_list, command->full_cmd);

      command -> run_background = tokenize (command->full_cmd, command);
  }

  return;
}



int read_file_path(cmd cmd_list[], char* full_cmd){

  char *cmd_ptr = full_cmd;
  char *file_ptr;
  int cmd_list_index = 0;
  int cmd_stored = 0;

  skip_leading_space(&cmd_ptr);

  //copy each file path of each semi-command
  while (*cmd_ptr != '\0'){

    skip_leading_space(&cmd_ptr);

    file_ptr = cmd_list[cmd_list_index].file_path;

    cmd_ptr = copy_string(cmd_ptr, file_ptr);

    cmd_stored++;

    cmd_list_index++;

    //pointer moves to the next file path
    for(;*cmd_ptr != pipe_ && *cmd_ptr != '\0'; cmd_ptr++);

    //read passes pipe '|'
    if (*cmd_ptr != space)
      cmd_ptr++;

  }

  return cmd_stored;


}



char* copy_string(char* orig_ptr, char* copy_ptr) {

  while (*orig_ptr != space && *orig_ptr != '\0') {

    *copy_ptr = *orig_ptr;

    orig_ptr++;

    copy_ptr++;
  }

  *copy_ptr = '\0';

  return orig_ptr;
}

int tokenize(char full_cmd[], cmd_pipe* command) {

    char* cmd_line_ptr = full_cmd;
    int cmd_list_index = 0;
    int token_list_index = 0;
    int run_background = 0;

    while (*cmd_line_ptr != '\0') {

        skip_leading_space(&cmd_line_ptr);

        // Handle pipe character
        if (*cmd_line_ptr == '|') {

	    handle_pipe (&cmd_line_ptr, command, &token_list_index, &cmd_list_index);

	    continue; 
        }

        // Handle input/output redirection
        if (*cmd_line_ptr == '<' || *cmd_line_ptr == '>') {

	    handle_redireaction(&cmd_line_ptr, command);

	    continue; 
        }
	
	// Handle background execution character
        if (*cmd_line_ptr == '&') {
         
	    handle_and (&cmd_line_ptr, &run_background);

            continue; 
        }

	handle_command(&cmd_line_ptr, command, &token_list_index, &cmd_list_index);

    }

    // Null-terminate the last token
    command->cmd_list[cmd_list_index].cmd_token[token_list_index] = NULL;

    command->cmd_list[cmd_list_index].token_num = token_list_index;

    return run_background;
}

void handle_command(char** cmd_line_ptr, cmd_pipe* command, int *token_list_index, int* cmd_list_index){

    // Copy each command flag to the token list
    command -> cmd_list[*cmd_list_index].cmd_token[*token_list_index] = *cmd_line_ptr;

    (*token_list_index)++;

    // Skip to the next space or the end of the command
    while (**cmd_line_ptr != ' '   &&
	   **cmd_line_ptr != '|'   &&
	   **cmd_line_ptr != '<'   &&
	   **cmd_line_ptr != '>'   &&
	   **cmd_line_ptr != '&'   &&
	   **cmd_line_ptr != '\0') 

	(*cmd_line_ptr)++;
    
    
    if (**cmd_line_ptr == ' ') {

	**cmd_line_ptr = '\0'; // Null-terminate the token

	(*cmd_line_ptr)++;
    }
    
    skip_leading_space(cmd_line_ptr);

    return;
    

}

void handle_pipe(char** cmd_line_ptr, cmd_pipe* command, int *token_list_index, int* cmd_list_index){

 // set NULL at the end of the token list
 command -> cmd_list[*cmd_list_index].cmd_token[*token_list_index] = NULL;

 command -> cmd_list[*cmd_list_index].token_num = *token_list_index;
 
 (*cmd_list_index)++;

 *token_list_index = 0;

 (*cmd_line_ptr)++; // Move past the '|'

 skip_leading_space(cmd_line_ptr);

 return;

}

void handle_and (char** cmd_line_ptr, int *run_background){


    (*cmd_line_ptr)++; // Move past the '&'

    skip_leading_space(cmd_line_ptr);

    *run_background = 1;
	    

    return;

}

void handle_redireaction (char ** cmd_line_ptr, cmd_pipe* command){

    char* redirection_target;
    char redir_char = **cmd_line_ptr;
    
    (*cmd_line_ptr)++; // Move past the redirection character
    
    skip_leading_space(cmd_line_ptr);
    
    redirection_target = (redir_char == '<') ? command -> cmd_input_file : command -> cmd_output_file;

    // Copy the file path to the redirection_target
    while (**cmd_line_ptr != ' '   &&
	   **cmd_line_ptr != '|'   &&
	   **cmd_line_ptr != '<'   &&
	   **cmd_line_ptr != '>'   &&
	   **cmd_line_ptr != '&'   &&
	   **cmd_line_ptr != '\0')  {
	
	*redirection_target = **cmd_line_ptr;
	
	(*cmd_line_ptr)++;
    
	redirection_target++;
    }

    *redirection_target = '\0'; // Null-terminate the redirection target
    
    return;
}


void skip_leading_space(char** list_ptr){

  char tab = 0x9;

  for(; **list_ptr == space || **list_ptr == tab; (*list_ptr)++);

  return;

}


void flush_data(cmd_pipe* command) {
    
    int len = command->full_cmd_len;
    int stored = command->cmd_stored;
    int cmd_index = 0;
    int token_index = 0;
    char* temp;

    // If the command line = "exit", flush is not needed
    if (exit_check(command->full_cmd) == 0)
        return;
    
    // Clean full command line
    while (len >= 0) {
        command->full_cmd[len] = '\0';
        len--;
    }

    len = 0;
        
    // Clean input_file and output_file
    while (command->cmd_input_file[len] != '\0' || command->cmd_output_file[len] != '\0') {

	command->cmd_input_file[len] = '\0';

	command->cmd_output_file[len] = '\0';

	len++;
    }

    // Clean token list & file path
    while (cmd_index < stored) {

	temp = command->cmd_list[cmd_index].cmd_token[token_index];

        // Clean token list
        while (temp != NULL) {

	    if (command -> full_cmd_len != -99)

		command->cmd_list[cmd_index].cmd_token[token_index] = NULL;

	    token_index++;

	    temp = command->cmd_list[cmd_index].cmd_token[token_index];
        }

        command->cmd_list[cmd_index].token_num = 0;

        temp = command->cmd_list[cmd_index].file_path;

        // Clean file_path
        while (*temp != '\0') {

	    *temp = '\0';

	    temp++;
        }

        // Reset
        token_index = 0;

	cmd_index++;
    }

    command->run_background = 0;
    command->cmd_stored = 0;
    command->full_cmd_len = 0;

    return;
}

int exit_check(const char cmd_line[]){

  const char exit[5] = {'e','x','i','t','\0'};
  int index = 0;

  //check each element in both String if they are match
  while (*cmd_line != '\0' && exit[index] != '\0') {

    if (*cmd_line != exit[index]) 
      return -1;

    cmd_line++;

    index++;

  }

  // check the last if they are both NULL
  if (*cmd_line == '\0' && exit[index] == '\0')
    return 0;


    return -1;
}

