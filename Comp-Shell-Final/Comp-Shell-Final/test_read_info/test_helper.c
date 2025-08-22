#include "test_helper.h"

void set_all_to_null(cmd_pipe *cmd){

    int index = 0;
    int temp = 0;

    cmd -> run_background = 0;
    cmd -> cmd_stored = 0;
    cmd -> full_cmd_len = 0;
    
    for(index = 0; index <= FILE_MAXLEN;index++){
	cmd -> cmd_input_file[index] = '\0';
	cmd -> cmd_output_file[index] = '\0';
    }
	

    for(index = 0 ; index <= CMD_MAXLEN; index++)
	cmd -> full_cmd[index] = '\0';

    for(index = 0; index <= MAX_PIPE; index++)
    {
	cmd -> cmd_list[index].token_num;

	for(temp = 0; temp <= FILE_MAXLEN; temp++)
	    cmd -> cmd_list[index].file_path[temp] = '\0';
	
	for (temp = 0; temp <= MAX_TOKEN_STORE; temp++)
	    cmd -> cmd_list[index].cmd_token[temp] = NULL;
	
    }
    

    return;
}

int compare_two_struct (cmd_pipe left, cmd_pipe right){

    int index = 0;
    int temp = 0;

    if (left.run_background != right.run_background){
	printf("run_background\n");
	return 0;
    }
    if (left.cmd_stored != right.cmd_stored){
	printf("cmd_stored\n");
	return 0;
    }
    if (left.full_cmd_len != right.full_cmd_len){
	printf("cmd_len\n");
	return 0;
    }

    for(index = 0; index <= FILE_MAXLEN; index++){
	if (left.cmd_input_file[index] != right.cmd_input_file[index]){
	    printf("input_file_cmd\n");
	    return 0;
	}

	if(left.cmd_output_file[index] != right.cmd_output_file[index]){
	    printf("output_file_cmd\n");
	    return 0;
	}


	
    }for(index = 0; index <= CMD_MAXLEN; index++){
	
	if (left.full_cmd[index] != right.full_cmd[index]){
	    printf("index: %d\n",index);
	    printf("full_cmd\n");
	    return 0;
	}
	
    }for(index = 0; index <= MAX_PIPE; index++){
	
        for(temp = 0; temp <= FILE_MAXLEN; temp++){

	    if(left.cmd_list[index].file_path[temp] != right.cmd_list[index].file_path[temp]){
		printf("file_path\n");
		return 0;
		
	    }
	    
	}
	
    }if (left.full_cmd_len == -99 && right.full_cmd_len == -99){

	for (index = 0; index <= MAX_TOKEN_STORE; index++)
	    if (left.cmd_list[index].cmd_token[index] != right.cmd_list[index].cmd_token[index]){
		printf("cmd_token\n");
		return 0;
	    }
    }else{
    
	char* left_ptr;
	char* right_ptr;
	int cmd_index = 0;
	int token_index = 0;
	
	while(cmd_index <= MAX_PIPE){
	    
	    while(token_index <= MAX_TOKEN_STORE){
		
		left_ptr = left.cmd_list[cmd_index].cmd_token[token_index];
		right_ptr = right.cmd_list[cmd_index].cmd_token[token_index];


		if (left_ptr != NULL && right_ptr != NULL){

		    while(*left_ptr != '\0' && *right_ptr != '\0'){
			
			if (*left_ptr != *right_ptr){
			    printf("cmd_token\n");
			    return 0;
			}
			
			left_ptr++;
			right_ptr++;
		    }

		    
		    if(*left_ptr != '\0' && *right_ptr != '\0')
			return 0;

		}
		
		token_index ++;
	    }
	    
	    cmd_index ++;
	    
	    token_index = 0;
	}
	
	
	
    }
    
    
    return 1;
    
}
char* copy_string_(char* orig_ptr, char* copy_ptr) {

  while (*orig_ptr != '\0') {

    *copy_ptr = *orig_ptr;

    orig_ptr++;

    copy_ptr++;
  }

  *copy_ptr = '\0';

  return orig_ptr;
}

void print_cmd (cmd_pipe command){

  int file_index = 0;
  int cmd_index = 0;
  int token_index = 0;
  int stored = command.cmd_stored;
  char* string;

  printf("\n");
  printf("cmd_len: %d\n", command.full_cmd_len);
  printf("cmd_stored: %d\n", command.cmd_stored);

  if (command.run_background == 1)
    printf("& found\n");
  else
    printf("& not found\n");
  
  printf("full_cmd: %s\n", command.full_cmd);
  
  
  printf (" \nEach command file path: \n");
  
  while (cmd_index < stored){
    
    printf ("%d: ", cmd_index);
      
    while (command.cmd_list[cmd_index].file_path[file_index] != '\0'){

      printf("%c",command.cmd_list[cmd_index].file_path[file_index]);
      
      file_index++;

      
    }

    printf("\n");

    cmd_index++;

    file_index = 0;

  }

  printf (" \nEach CMD token \n\n");

  cmd_index = 0;
  token_index = 0;


  
  while (cmd_index < stored){

    string = command.cmd_list[cmd_index].cmd_token[token_index];

    printf ("Token:%d \n", command.cmd_list[cmd_index]. token_num);
    
    printf ("cmd index:%d \n", cmd_index);

    while (string != NULL){

            
      printf ("%d:  %s \n", token_index, string);

      token_index++;

      string = command.cmd_list[cmd_index].cmd_token[token_index];


    }
    
    token_index = 0;

    cmd_index++;
    
    printf("\n");

  }
  
  printf ("cmd_intput_file:  %s \n", command.cmd_input_file);
  printf ("cmd_output file:  %s \n", command.cmd_output_file);
  
  
  printf("\n\n");
  
  return;

  
}
