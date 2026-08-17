all : light

light: main.o funcs.o
	gcc -o light main.o funcs.o

main.o : main.c traffic.h
	gcc -c main.c

funcs.o : funcs.c traffic.h
	gcc -c funcs.c

clean:
	rm *.o light