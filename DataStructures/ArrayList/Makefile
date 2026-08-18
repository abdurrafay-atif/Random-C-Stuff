all : test

test: arraylist_tests.o arraylist_funcs.o
	gcc -o test arraylist_tests.o arraylist_funcs.o

arraylist_tests.o : arraylist_tests.c arraylist.h
	gcc -c arraylist_tests.c

arraylist_funcs.o : arraylist_funcs.c arraylist.h
	gcc -c arraylist_funcs.c

clean:
	rm *.o test