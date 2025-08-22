shell: shell.o read_info.o run_cmd.o
	gcc shell.o read_info.o run_cmd.o -o shell
	rm -f *.o

shell.o: shell.c
	gcc -c shell.c


read_info.o: read_info.c
	gcc -c read_info.c


run_cmd.o: run_cmd.c
	gcc -c run_cmd.c
