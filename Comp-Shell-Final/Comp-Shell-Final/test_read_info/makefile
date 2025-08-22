TESTS=tst_read_info
MODULES=tst_read_info.o test_helper.o read_info.o read_info.h

GCOVFLAGS=-fprofile-arcs -ftest-coverage
GTFLAGS= -lgtest -lgtest_main -pthread

$(TESTS): $(MODULES)

	g++  $(GTFLAGS) $(MODULES) $(GCOVFLAGS) -o $(TESTS)

	./$(TESTS)

	gcov tst_read_info.c 2> /dev/null | grep -A 1 read_info.c

	find . -maxdepth 1 -type f -name "*.gcov" -not -name "read_info.c.gcov" -not -name "tst_read_info.c.gcov" -delete

	rm -f  *.*~ *.gch  *.o *.gcda *.gcno 




all:	$(TESTS) 

clean:
	rm -f $(TESTS)  *.*~ *.gch *.gcov *.o  *.gcda *.gcno	

read_info.o: read_info.c read_info.h
	gcc $(GTFLAGS) $(GCOVFLAGS) -c read_info.c

tst_read_info.o: tst_read_info.c test_helper.h read_info.h
	g++ $(GTFLAGS) $(GCOVFLAGS) -c tst_read_info.c read_info.h

test_helper.o: test_helper.c read_info.h
	g++ $(GTFLAGS) $(GCOVFLAGS) -c test_helper.c
