#ifndef READ_INFO_H
#define READ_INFO_H

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
/*read_info.h*/

/*
  These functions take user input command line and store it to each cmd struct. 
*/

#define CMD_MAXLEN    127
#define EXTRA_CHAR_SPACE 1
#define MAX_TOKEN_STORE 50
#define MAX_TOKEN_LEN 50
#define STANDARD_INPUT 0
#define STANDARD_OUTPUT 1
#define FILE_MAXLEN 50
#define MAX_PIPE 50


typedef struct{

  int   token_num; //indicateds how many token is stored in *cmd_token
  char  file_path[FILE_MAXLEN + 1]; //String that contains a executable program file path 
  char  *cmd_token[MAX_TOKEN_STORE + 1]; //  stores file path and flag(s) of a command line

}cmd;


typedef struct{

  int run_background;  // indicated if the commanline run in background 
  int cmd_stored;      // indicated how many cmd is read 
  int full_cmd_len;    // lenth of command line
  cmd cmd_list[MAX_PIPE + 1];       // read cmd info and stores
  char full_cmd[CMD_MAXLEN + 1];    // the command line useer input
  char cmd_input_file[FILE_MAXLEN + 1];  // Input file path
  char cmd_output_file[FILE_MAXLEN + 1]; // Output file path
}cmd_pipe;

static char const space = ' ';
static char const pipe_ = '|';
static char const inRedirect = '<';
static char const outRedirect = '>';


/*
Function: print

Purpose: Print a String or any char array with a system call write().


Input:
        line - a char string that will be printed to the screen.

	print_len - The length of a string that being input. If the length
	            is unknow, passing in 0 then the function counts the 
	            string length for you. 
*/

void print (char *line, int const print_len);

/*
Function: read_argv

Purpose: Reads command line from initiating a program then stores 
         it to struct.

Input:
         command - the cmd_pipe sturct that the info need to be stored to.

	 argv    - the command line input while starting the program.

Details:
         Copy the index 1 String (known as file path of a executable program) file path array
	 also lets pointers of token array points at each argv inputs.

*/
void read_argv(cmd_pipe *command, char *argv[]);

/*
Function: read_argv_info

Purpose: Read each argv String and correctly stores them into each member of a command struct.
         

Input:
         command   - the cmd_pipe sturct that the info need to be stored to.

	 argv_ptr  - char** pointer points at *argv[]

	 cmd_index - a counter that indicated how many semi command has been stored

	 
Return:
         char* type which points to the next semi command line.
	 it eithers points at NULL or pipe '|'
	 

Details:
         Reading each String checking whther the string is '>' and '<', '&'
	 or a normal comman line and flags

*/

char** read_argv_info(char** argv_ptr, cmd_pipe *command, int cmd_index);
/*
Function: read_cmd_line

Purpose: Reads user input command line and stores it to full_cmd variable then 
         passes it to others functions in order to store each info to each struct elements.

Input:   
         command - the cmd_pipe sturct that the info need to be stored to.


Details:
         This function called read_file_path and tokenize with certain element in struct. 
         

*/

void read_cmd_line(cmd_pipe *command);
/*
Function: read_file_path

Purpose:  Break down the user input pipe command line to and only copy the first 
          part (known as file path) to specific String. Lastly returns how many
	  semi-command line has been stored in the command line.

Input:
          cmd_list - the file path String to stored at

	  full_cmd - the command line read from user

Returns:
          A int vatiable which indicates how many semi-commane line has be stored.

*/
int read_file_path(cmd cmd_list[], char* full_cmd);

/*
Function: Tokenize Command Line Input

Input:
   full_cmd - The complete command line input.
   command - A pointer to the cmd_pipe structure where parsed information is stored.

Return:
   An integer flag indicating whether the command should run in the background.

Detail:
   This function parses the command line input, separates it into individual tokens,
   and handles input/output redirection and background execution.
   It populates the cmd_pipe structure with the parsed information.
   The run_background flag is set if the command should run in the background.

*/
int tokenize(char full_cmd[], cmd_pipe* command);

/*
Fcuntion: handle_command

Purpose:  While encounter a command, it tokenizes the command and stores it to correcly position.

Input:
          cmd_line_ptr - a ptr that points at the beginging of a command.

	  command - the command struct that store the info of a command.

	  token_list_index - guide where to store the token in a token_list array.

	  cmd_list_index - guide where to store the token in a cmd struct array.

Detail:
          This function copy char by char to target array with the guide of token_line_index
	  and cmd_list_index 

*/
void handle_command(char** cmd_line_ptr, cmd_pipe* command, int *token_list_index, int* cmd_list_index);
/*
Fcuntion: handle_pipe

Purpose:  While encounter a pipe sign, It resets vartible for the next input.

Input:
          cmd_line_ptr - a ptr that points at pipe sign.

	  command - the command struct that store the info of a command.

	  token_list_index - it is store at token number indicated how many tokenize there are and reset to 0.

	  cmd_list_index - increment by 1 since 1 semi command has been read.

Detail:
          It resets the token_list_index and increment cmd_list_index.
          Also stores its token number at a single cmd struct int. then set null and the end of 
	  the token list. 

*/
void handle_pipe(char** cmd_line_ptr, cmd_pipe* command, int *token_list_index, int* cmd_list_index);
/*
Fcuntion: handle_and

Purpose:  While encounter a and sign, It set the run_background to yes.

Input:
          cmd_line_ptr - a ptr that points at and sign.

	  run_background - it is set to be yes because there is and sign

*/

void handle_and(char** cmd_ilne_ptr, int *run_background);

/*
Fcuntion: handle_redireaction

Purpose:  While encounter '>' or '<', It copy the file name in to array 

Input:
          cmd_line_ptr - a ptr that points at and sign.

	  command - file name will be stored at this struct

Details:
          if it is '>' the file name will be stored at output_file
	  else
	  intput_file
*/

void handle_redireaction (char ** cmd_line_ptr, cmd_pipe* command);


/*
Fcuntion: skip_leading_space

Purpose:  Given a String and read passes all the leading white space
          since the pointer pass by char**, it is modify in the function.

Input:
          list_prt - A pointer to pointer String 

*/
void skip_leading_space(char** list_ptr);

/*
Function: Flush Command Data

Input:
   command - A pointer to the cmd_pipe structure to be cleared.

Detail:
   This function clears the data stored in the cmd_pipe structure.

*/
void flush_data (cmd_pipe *command);
/*
Fcuntion: exit_check

Purpose:  Check if user input "exit" 

Input: 
          line - the user input command line

Return    
          If it is match with "exit" 
	  return 1
	  else 0

*/
int exit_check (const char line[]);
/*
Fcuntion: Copy a String to another String

Input:
          orig_ptr - the String that is being copyed.

	  copy_prt - the String that store the copyed String

       until_space - copy the String until a white space read
	             
Return
          A char pointer that where the point at the orig String
	  stop copying.

Detail:   
          By default the string will be copy until read NULL
	  If until_space = 1, it stop while encounter white space
	  if until_space = 0, defualt copy style.


*/
char* copy_string (char* orig_ptr , char* copy_ptr);
/*
Function: Handle Input Redirection

Input:
   cmd_line_ptr - The command line pointer.
   input_fd - A pointer to the input file descriptor.

Return:
   A char pointer that advances to the next token after input redirection.

Detail:
   This function handles input redirection ("<").
   It updates the input file descriptor and advances the command line pointer accordingly.

*/
char* handle_input_redirection(char* cmd_line_ptr, int* input_fd);
/*
Function: Handle Output Redirection

Input:
   cmd_line_ptr - The command line pointer.
   output_fd - A pointer to the output file descriptor.

Return:
   A char pointer that advances to the next token after output redirection.

Detail:
   This function handles output redirection (">").
   It updates the output file descriptor and advances the command line pointer accordingly.

*/
char* handle_output_redirection(char* cmd_line_ptr, int* output_fd);
/*
Function: Handle Background Execution

Input:
   cmd_line_ptr - The command line pointer.
   run_background - A pointer to the run_background flag.

Return:
   A char pointer that advances to the next token after background execution.

Detail:
   This function handles background execution ("&").
   It sets the run_background flag and advances the command line pointer accordingly.

*/
char* handle_background_execution(char* cmd_line_ptr, int* run_background);
/*
Function: Copy Command Flags

Input:
   cmd_line_ptr - The command line pointer.
   command - A pointer to the cmd_pipe structure.
   cmd_list_index - A pointer to the index of the command list.
   token_list_index - A pointer to the token list index.

Return:
   A char pointer that advances to the next token after copying command flags.

Detail:
   This function copies the command flags and tokens to the cmd_pipe structure
   while managing token lists and indices.

*/
char* copy_command_flags(char* cmd_line_ptr, cmd_pipe* command, int* cmd_list_index, int* token_list_index);

#endif
