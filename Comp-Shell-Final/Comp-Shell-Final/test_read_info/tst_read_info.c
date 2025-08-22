#include "read_info.c"
#include "test_helper.h"
#include <gtest/gtest.h>

TEST(print, print_sth){

    char sth[] = "The test";
    char sthh[] = " begins\n";
    int len = sizeof (sth) - 1;

    print(sth,len);
    print(sthh,0);
    
    ASSERT_EQ(1,1);

}



TEST(read_argv, passing_NULL)
{
    cmd_pipe cmd;
    cmd_pipe empty_cmd;
    int sample_size = 10;
    char* argv[sample_size + 1];    
    
    for (int index = 0; index <= sample_size; index++)
	argv[index] = NULL;
    
    set_all_to_null(&cmd);
    set_all_to_null(&empty_cmd);
    
    empty_cmd.full_cmd_len = -99;    
    read_argv(&cmd, argv);
    
    ASSERT_EQ(compare_two_struct(empty_cmd, cmd),1);

}

TEST(read_argv, single_command_line)
{
    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    int sample_size = 10;
    char* argv[sample_size + 1];
    char shell[] = "./shell";
    char ls[] = "/bin/ls";
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
    
    for (int index = 0; index <= sample_size; index++)
	argv[index] = NULL;
    
    argv[0] = shell;
    argv[1] = ls;

    manual_cmd.cmd_stored = 1;
    manual_cmd.full_cmd_len = -99;
    manual_cmd.cmd_list[0].cmd_token[0] = argv[1];
    manual_cmd.cmd_list[0].token_num = 1;
    manual_cmd.cmd_list[0].cmd_token[0] = argv[1];
    copy_string(argv[1], manual_cmd.cmd_list[0].file_path);

    read_argv(&function_cmd, argv);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);
    
}


TEST(read_argv, single_command_line_with_flags)
{
    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    int sample_size = 10;
    char* argv[sample_size + 1];
    char shell[] = "./shell";
    char ls[] = "/bin/ls";
    char flag1[] = "-a";
    char flag2[] = "-l";

    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
    
    for (int index = 0; index <= sample_size; index++)
	argv[index] = NULL;
    
    argv[0] = shell;
    argv[1] = ls;
    argv[2] = flag1;
    argv[3] = flag2;


    manual_cmd.cmd_stored = 1;
    manual_cmd.full_cmd_len = -99;

    manual_cmd.cmd_list[0].cmd_token[0] = argv[1];
    manual_cmd.cmd_list[0].cmd_token[1] = argv[2];
    manual_cmd.cmd_list[0].cmd_token[2] = argv[3];
    
    manual_cmd.cmd_list[0].token_num = 3;
    
    copy_string(argv[1], manual_cmd.cmd_list[0].file_path);
        
    read_argv(&function_cmd, argv);
  
    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);
    
}

TEST(read_argv, two_command_line_with_pipe)
{
    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    int sample_size = 10;
    char* argv[sample_size + 1];
    char shell[] = "./shell";
    char ls[] = "/bin/ls";
    char wc[] = "/bin/wc";
    char pipe = pipe_;

    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
    
    for (int index = 0; index <= sample_size; index++)
	argv[index] = NULL;
    
    argv[0] = shell;
    argv[1] = ls;
    argv[2] = &pipe;
    argv[3] = wc;


    manual_cmd.cmd_stored = 2;
    manual_cmd.full_cmd_len = -99;

    manual_cmd.cmd_list[0].cmd_token[0] = argv[1];
    manual_cmd.cmd_list[1].cmd_token[0] = argv[3];
        
    manual_cmd.cmd_list[0].token_num = 1;
    manual_cmd.cmd_list[1].token_num = 1;
    
    copy_string(argv[1], manual_cmd.cmd_list[0].file_path);
    copy_string(argv[3], manual_cmd.cmd_list[1].file_path);
        
    read_argv(&function_cmd, argv);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);
    
}

TEST(read_argv, two_command_line_with_pipe_and_flags)
{
    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    int sample_size = 10;
    char* argv[sample_size + 1];
    char shell[] = "./shell";
    char ls[] = "/bin/ls";
    char wc[] = "/bin/wc";
    char a[] = "-a";
    char l[] = "-l";
    char pipe = pipe_;

    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
    
    for (int index = 0; index <= sample_size; index++)
	argv[index] = NULL;
    
    argv[0] = shell;
    argv[1] = ls;
    argv[2] = a;
    argv[3] = l;
    argv[4] = &pipe;
    argv[5] = wc;
    argv[6] = l;

    manual_cmd.cmd_stored = 2;
    manual_cmd.full_cmd_len = -99;

    manual_cmd.cmd_list[0].cmd_token[0] = argv[1];
    manual_cmd.cmd_list[0].cmd_token[1] = argv[2];
    manual_cmd.cmd_list[0].cmd_token[2] = argv[3];

    manual_cmd.cmd_list[1].cmd_token[0] = argv[5];
    manual_cmd.cmd_list[1].cmd_token[1] = argv[6];
        
    manual_cmd.cmd_list[0].token_num = 3;
    manual_cmd.cmd_list[1].token_num = 2;
    
    copy_string(argv[1], manual_cmd.cmd_list[0].file_path);
    copy_string(argv[5], manual_cmd.cmd_list[1].file_path);
        
    read_argv(&function_cmd, argv);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);
    
}

TEST(read_argv, single_command_line_with_OUTdirect)
{
    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    int sample_size = 10;
    char* argv[sample_size + 1];
    char shell[] = "./shell";
    char ls[] = "/bin/ls";
    char txt[] = "a.txt";
    char outRedirect_ = '>';
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
    
    for (int index = 0; index <= sample_size; index++)
	argv[index] = NULL;
    
    argv[0] = shell;
    argv[1] = ls;
    argv[2] = &outRedirect_;
    argv[3] = txt;

    manual_cmd.cmd_stored = 1;
    manual_cmd.full_cmd_len = -99;
    manual_cmd.cmd_list[0].cmd_token[0] = argv[1];
    manual_cmd.cmd_list[0].token_num = 1;
    
    copy_string(argv[3], manual_cmd.cmd_output_file);
    copy_string(argv[1], manual_cmd.cmd_list[0].file_path);
        
    read_argv(&function_cmd, argv);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);
    
}


TEST(read_argv, NO_command_line_with_INdirect)
{
    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    int sample_size = 10;
    char* argv[sample_size + 1];
    char shell[] = "./shell";
    char txt[] = "a.txt";
    char inRedirect_ = '<';
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
    
    for (int index = 0; index <= sample_size; index++)
	argv[index] = NULL;
    
    argv[0] = shell;
    argv[1] = &inRedirect_;
    argv[2] = txt;

    manual_cmd.full_cmd_len = -99;
    copy_string(argv[2], manual_cmd.cmd_input_file);

    read_argv(&function_cmd, argv);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);
    
}

TEST(read_argv, single_command_line_with_BOTHdirect)
{
    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    int sample_size = 10;
    char* argv[sample_size + 1];
    char shell[] = "./shell";
    char wc[] = "/bin/wc";
    char atxt[] = "a.txt";
    char btxt[] = "b/txt";
    char inRedirect_ = '<';
    char outRedirect_ = '>';
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
    
    for (int index = 0; index <= sample_size; index++)
	argv[index] = NULL;
    
    argv[0] = shell;
    argv[1] = wc;
    argv[2] = &inRedirect_;
    argv[3] = atxt;
    argv[4] = &outRedirect_;
    argv[5] = btxt;
    
    manual_cmd.cmd_stored = 1;
    manual_cmd.full_cmd_len = -99;
    manual_cmd.cmd_list[0].cmd_token[0] = argv[1];
    manual_cmd.cmd_list[0].token_num = 1;

    copy_string(argv[1], manual_cmd.cmd_list[0].file_path);
    copy_string(argv[3], manual_cmd.cmd_input_file);
    copy_string(argv[5], manual_cmd.cmd_output_file);
    
    read_argv(&function_cmd, argv);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);
    
}


TEST(read_argv, two_command_line_with_BOTHdirect_and_pipe)
{
    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    int sample_size = 10;
    char* argv[sample_size + 1];
    char shell[] = "./shell";
    char wc[] = "/bin/wc";
    char atxt[] = "a.txt";
    char btxt[] = "b/txt";
    char inRedirect_ = '<';
    char outRedirect_ = '>';
    char pipe = pipe_;
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
    
    for (int index = 0; index <= sample_size; index++)
	argv[index] = NULL;
    
    argv[0] = shell;
    argv[1] = wc;
    argv[2] = &inRedirect_;
    argv[3] = atxt;
    argv[4] = &pipe;
    argv[5] = wc;
    argv[6] = &outRedirect_;
    argv[7] = btxt;
    
    manual_cmd.cmd_stored = 2;
    manual_cmd.full_cmd_len = -99;
    manual_cmd.cmd_list[0].cmd_token[0] = argv[1];
    manual_cmd.cmd_list[1].cmd_token[0] = argv[5];
    manual_cmd.cmd_list[0].token_num = 1;
    manual_cmd.cmd_list[1].token_num = 1;

    
    copy_string(argv[1], manual_cmd.cmd_list[0].file_path);
    copy_string(argv[5], manual_cmd.cmd_list[1].file_path);

    copy_string(argv[3], manual_cmd.cmd_input_file);
    copy_string(argv[7], manual_cmd.cmd_output_file);
    
    read_argv(&function_cmd, argv);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);
    
}




TEST(read_argv, three_command_line_with_BOTHdirect_pipe_and_Percent_sign)
{
    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    int sample_size = 20;
    char* argv[sample_size + 1];
    char shell[] = "./shell";
    char wc[] = "/bin/wc";
    char cat[] = "/bin/cat";
    char grep[] = "grep";
    char c[] = ".c";
    char atxt[] = "a.txt";
    char btxt[] = "b/txt";
    char inRedirect_ = '<';
    char outRedirect_ = '>';
    char pipe = pipe_;
    char n = '&';
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
    
    for (int index = 0; index <= sample_size; index++)
	argv[index] = NULL;
    
    argv[0] = shell;
    argv[1] = cat;
    argv[2] = &inRedirect_;
    argv[3] = atxt;
    argv[4] = &pipe;
    argv[5] = grep;
    argv[6] = c;
    argv[7] = &pipe;
    argv[8] = wc;
    argv[9] = &outRedirect_;;
    argv[10] = btxt;
    argv[11] = &n;
    
    manual_cmd.cmd_stored = 3;
    manual_cmd.full_cmd_len = -99;
    manual_cmd.run_background = 1;
    
    manual_cmd.cmd_list[0].cmd_token[0] = argv[1];
    manual_cmd.cmd_list[1].cmd_token[0] = argv[5];
    manual_cmd.cmd_list[1].cmd_token[1] = argv[6];
    manual_cmd.cmd_list[2].cmd_token[0] = argv[8];
    
    manual_cmd.cmd_list[0].token_num = 1;
    manual_cmd.cmd_list[1].token_num = 2;
    manual_cmd.cmd_list[2].token_num = 1;
    
    copy_string(argv[1], manual_cmd.cmd_list[0].file_path);
    copy_string(argv[5], manual_cmd.cmd_list[1].file_path);
    copy_string(argv[8], manual_cmd.cmd_list[2].file_path);

    copy_string(argv[3], manual_cmd.cmd_input_file);
    copy_string(argv[10], manual_cmd.cmd_output_file);
    
    read_argv(&function_cmd, argv);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);
    
}

TEST(read_cmd_line, NO_cmd_line_input){

    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    char cmd_line [] = "";
    int len = sizeof (cmd_line);
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);

    manual_cmd.full_cmd_len = len;
    function_cmd.full_cmd_len = len;
    
    copy_string(cmd_line, manual_cmd.full_cmd);
    copy_string(cmd_line,function_cmd.full_cmd);
        
    read_cmd_line(&function_cmd);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);
    
        
}


TEST(read_cmd_line, single_cmd_line_input){

    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    char cmd_line [] = "/bin/ls";
    int len = sizeof (cmd_line);
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);

    manual_cmd.cmd_stored = 1;
    manual_cmd.full_cmd_len = len;
    copy_string(cmd_line, manual_cmd.full_cmd);
    
    manual_cmd.cmd_list[0].token_num = 1;
    copy_string(cmd_line, manual_cmd.cmd_list[0].file_path);
    manual_cmd.cmd_list[0].cmd_token[0] = cmd_line;


    function_cmd.full_cmd_len = len;
    copy_string(cmd_line,function_cmd.full_cmd);
    read_cmd_line(&function_cmd);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);
    
    ASSERT_EQ(1,1);
    
}


TEST(read_cmd_line, single_cmd_line_with_flags){

    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    char cmd_line[] = "/bin/ls -a -l";
    char ls[] = "/bin/ls";
    char a[] = "-a";
    char l[] = "-l";
    int len = sizeof(cmd_line);
		
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
   
    manual_cmd.cmd_stored = 1;
    manual_cmd.full_cmd_len = len;
    function_cmd.full_cmd_len = len;
    
    copy_string(cmd_line, function_cmd.full_cmd);
    copy_string(cmd_line, manual_cmd.full_cmd);
    copy_string(ls, manual_cmd.cmd_list[0].file_path);

    manual_cmd.cmd_list[0].cmd_token[0] = ls;
    manual_cmd.cmd_list[0].cmd_token[1] = a;
    manual_cmd.cmd_list[0].cmd_token[2] = l;
    manual_cmd.cmd_list[0].token_num = 3;

    read_cmd_line(&function_cmd);
   
    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);
    
}
TEST(read_cmd_line, two_cmd_line_with_pipe){

    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    char cmd_line[] = "/bin/ls | /bin/wc";
    char ls[] = "/bin/ls";
    char wc[] = "/bin/wc";
    char pipe = pipe_;
    int len = sizeof(cmd_line);
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
            
    manual_cmd.cmd_stored = 2;
    manual_cmd.full_cmd_len = len;
    function_cmd.full_cmd_len = len;

    manual_cmd.cmd_list[0].cmd_token[0] = ls;
    manual_cmd.cmd_list[1].cmd_token[0] = wc;
    
    manual_cmd.cmd_list[0].token_num = 1;
    manual_cmd.cmd_list[1].token_num = 1;

    copy_string(ls, manual_cmd.cmd_list[0].file_path);
    copy_string(wc, manual_cmd.cmd_list[1].file_path);

    copy_string_(cmd_line, function_cmd.full_cmd);
    
    read_cmd_line(&function_cmd);

    // cmd line has been inserted '\0' for tokenize
    // as long as tokenize list is right cmd_line can be igonre
    copy_string_(cmd_line, function_cmd.full_cmd);
    copy_string_(cmd_line, manual_cmd.full_cmd);
    
    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);    
}

TEST(read_cmd_line,two_cmd_line_with_pipe_and_flags){
    
    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    char cmd_line[] = "/bin/ls -a -l | /bin/wc -l";
    char ls[] = "/bin/ls";
    char wc[] = "/bin/wc";
    char a[] = "-a";
    char l[] = "-l";
    char pipe = pipe_;
    int len = sizeof(cmd_line);
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
            
    manual_cmd.cmd_stored = 2;
    manual_cmd.full_cmd_len = len;
    function_cmd.full_cmd_len = len;

    manual_cmd.cmd_list[0].cmd_token[0] = ls;
    manual_cmd.cmd_list[0].cmd_token[1] = a;
    manual_cmd.cmd_list[0].cmd_token[2] = l;

    manual_cmd.cmd_list[1].cmd_token[0] = wc;
    manual_cmd.cmd_list[1].cmd_token[1] = l;
    
    
    manual_cmd.cmd_list[0].token_num = 3;
    manual_cmd.cmd_list[1].token_num = 2;

    copy_string(ls, manual_cmd.cmd_list[0].file_path);
    copy_string(wc, manual_cmd.cmd_list[1].file_path);

    copy_string_(cmd_line, function_cmd.full_cmd);
    
    read_cmd_line(&function_cmd);
    
    copy_string_(cmd_line, function_cmd.full_cmd);
    copy_string_(cmd_line, manual_cmd.full_cmd);
    
    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);    
}

TEST(read_cmd_line,single_command_line_with_OUTdirect){

    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    char cmd_line[] = "/bin/ls > a.txt";
    char ls[] = "/bin/ls";
    char txt[] = "a.txt";
    int len = sizeof(cmd_line);
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
            
    manual_cmd.cmd_stored = 1;
    manual_cmd.full_cmd_len = len;
    function_cmd.full_cmd_len = len;

    manual_cmd.cmd_list[0].cmd_token[0] = ls;
    copy_string(txt, manual_cmd.cmd_output_file);
        
    manual_cmd.cmd_list[0].token_num = 1;
    
    copy_string(ls, manual_cmd.cmd_list[0].file_path);
    copy_string_(cmd_line, function_cmd.full_cmd);
    
    read_cmd_line(&function_cmd);
    
    copy_string_(cmd_line, function_cmd.full_cmd);
    copy_string_(cmd_line, manual_cmd.full_cmd);
    
    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);    
}

TEST(read_cmd_line,single_command_line_with_INdirect){

    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    char cmd_line[] = "cat < a.txt";
    char cat[] = "cat";
    char txt[] = "a.txt";
    int len = sizeof(cmd_line);
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
            
    manual_cmd.cmd_stored = 1;
    manual_cmd.full_cmd_len = len;
    function_cmd.full_cmd_len = len;

    manual_cmd.cmd_list[0].cmd_token[0] = cat;
    copy_string(txt, manual_cmd.cmd_input_file);
        
    manual_cmd.cmd_list[0].token_num = 1;
    
    copy_string(cat, manual_cmd.cmd_list[0].file_path);
    copy_string_(cmd_line, function_cmd.full_cmd);
    
    read_cmd_line(&function_cmd);
    
    copy_string_(cmd_line, function_cmd.full_cmd);
    copy_string_(cmd_line, manual_cmd.full_cmd);
    
    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);    
}

TEST(read_cmd_line,single_command_line_with_BOTHdirect){

    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    char cmd_line[] = "wc < a.txt > b.txt";
    char wc[] = "wc";
    char atxt[] = "a.txt";
    char btxt[] = "b.txt";
    int len = sizeof(cmd_line);
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
            
    manual_cmd.cmd_stored = 1;
    manual_cmd.full_cmd_len = len;
    function_cmd.full_cmd_len = len;

    manual_cmd.cmd_list[0].cmd_token[0] = wc;
    copy_string(atxt, manual_cmd.cmd_input_file);
    copy_string(btxt, manual_cmd.cmd_output_file);

    manual_cmd.cmd_list[0].token_num = 1;
    
    copy_string(wc, manual_cmd.cmd_list[0].file_path);
    copy_string_(cmd_line, function_cmd.full_cmd);
    
    read_cmd_line(&function_cmd);
    
    copy_string_(cmd_line, function_cmd.full_cmd);
    copy_string_(cmd_line, manual_cmd.full_cmd);
    
    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);    
}

TEST(read_cmd_line,two_command_line_with_BOTHdirect_and_pipe){

    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    char cmd_line[] = "wc < a.txt | wc > b.txt";
    char wc[] = "wc";
    char atxt[] = "a.txt";
    char btxt[] = "b.txt";
    int len = sizeof(cmd_line);
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
            
    manual_cmd.cmd_stored = 2;
    manual_cmd.full_cmd_len = len;
    function_cmd.full_cmd_len = len;

    manual_cmd.cmd_list[0].cmd_token[0] = wc;
    manual_cmd.cmd_list[1].cmd_token[0] = wc;
    
    copy_string(atxt, manual_cmd.cmd_input_file);
    copy_string(btxt, manual_cmd.cmd_output_file);

    manual_cmd.cmd_list[0].token_num = 1;
    manual_cmd.cmd_list[1].token_num = 1;
    
    copy_string(wc, manual_cmd.cmd_list[0].file_path);
    
    copy_string(wc, manual_cmd.cmd_list[1].file_path);
    
    copy_string_(cmd_line, function_cmd.full_cmd);
    
    read_cmd_line(&function_cmd);
    
    copy_string_(cmd_line, function_cmd.full_cmd);
    copy_string_(cmd_line, manual_cmd.full_cmd);
    
    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);    
}

TEST(read_cmd_line_AND_flush_data ,three_command_line_with_BOTHdirect_pipe_and_Percent_sign){

    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;

    char cmd_line[] = "/bin/cat < a.txt | /bin/grep .c | /bin/wc -l > b.txt &";
    char wc[] = "/bin/wc";
    char cat[] = "/bin/cat";
    char grep[] = "/bin/grep";
    char c[] = ".c";
    char l[] = "-l";
    char atxt[] = "a.txt";
    char btxt[] = "b.txt";
    int len = sizeof(cmd_line);
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);

    manual_cmd.run_background = 1;
    manual_cmd.cmd_stored = 3;
    manual_cmd.full_cmd_len = len;
    function_cmd.full_cmd_len = len;
    manual_cmd.cmd_list[0].cmd_token[0] = cat;
    manual_cmd.cmd_list[1].cmd_token[0] = grep;
    manual_cmd.cmd_list[2].cmd_token[0] = wc;
    manual_cmd.cmd_list[2].cmd_token[1] = l;
        
    copy_string(atxt, manual_cmd.cmd_input_file);
    copy_string(btxt, manual_cmd.cmd_output_file);

    manual_cmd.cmd_list[0].token_num = 1;
    manual_cmd.cmd_list[1].token_num = 1;
    manual_cmd.cmd_list[2].token_num = 2;
    
    copy_string(cat, manual_cmd.cmd_list[0].file_path);
    
    copy_string(grep, manual_cmd.cmd_list[1].file_path);

    copy_string(wc, manual_cmd.cmd_list[2].file_path);
    
    copy_string_(cmd_line, function_cmd.full_cmd);
    
    read_cmd_line(&function_cmd);

    copy_string_(cmd_line, function_cmd.full_cmd);
    copy_string_(cmd_line, manual_cmd.full_cmd);
    
    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);    
    
    set_all_to_null(&manual_cmd);
    flush_data(&function_cmd);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);    

}
TEST(exit_check_AND_flush_data, input_with_exit000_NOT_EUQAL){

    
    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    char exit[] = "exit000";
    int len = sizeof(exit);
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
    
    manual_cmd.cmd_stored = 1;
    manual_cmd.full_cmd_len = len;
    function_cmd.full_cmd_len = len;

    manual_cmd.cmd_list[0].cmd_token[0] = exit;
            
    manual_cmd.cmd_list[0].token_num = 1;
        
    copy_string(exit, manual_cmd.cmd_list[0].file_path);
    
    copy_string(exit, function_cmd.full_cmd);
    copy_string(exit, manual_cmd.full_cmd);
                
    read_cmd_line(&function_cmd);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);    

    set_all_to_null(&manual_cmd);

    flush_data(&function_cmd);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);    
}

TEST(exit_check_AND_flush_data, input_with_exit){

    
    cmd_pipe function_cmd;
    cmd_pipe manual_cmd;
    char exit[] = "exit";
    int len = sizeof(exit);
    
    set_all_to_null(&function_cmd);
    set_all_to_null(&manual_cmd);
    
    manual_cmd.cmd_stored = 1;
    manual_cmd.full_cmd_len = len;
    function_cmd.full_cmd_len = len;

    manual_cmd.cmd_list[0].cmd_token[0] = exit;
            
    manual_cmd.cmd_list[0].token_num = 1;
        
    copy_string(exit, manual_cmd.cmd_list[0].file_path);
    
    copy_string(exit, function_cmd.full_cmd);
    copy_string(exit, manual_cmd.full_cmd);
                
    read_cmd_line(&function_cmd);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);    

    flush_data(&function_cmd);

    ASSERT_EQ(compare_two_struct(manual_cmd, function_cmd),1);    
}
/*
TEST(open_input_output_file, passing_exist_AND_not_exist_file_path){

    char exist_file[] = "test_purpose.txt";
    char not_exist_file[] = "random.txt";

    
    EXPECT_NE(open_input_file(exist_file),-1);    

    ASSERT_EQ(open_input_file(not_exist_file),-1);    

    EXPECT_NE(open_output_file(exist_file),-1);    

    ASSERT_EQ(open_output_file(NULL),-1);    


}
*/
