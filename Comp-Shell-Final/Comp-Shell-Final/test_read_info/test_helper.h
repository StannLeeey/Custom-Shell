#ifndef TEST_HELPER_H
#define TEST_HELPER_H

#include "read_info.h"

void set_all_to_null(cmd_pipe *cmd);
int compare_two_struct (cmd_pipe left, cmd_pipe right);
char* copy_string_(char* orig_ptr, char* copy_ptr);
void print_cmd (cmd_pipe command);
#endif
