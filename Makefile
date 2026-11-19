gcc_opt = -std=c99 -pedantic -Wimplicit-function-declaration -Wreturn-type -Wformat -g -c

all: finalproject.zip main test

finalproject.zip: Makefile *.c *.h
	zip finalproject.zip Makefile *.c *.h

main: main.o rbtree.o
	gcc main.o rbtree.o -o main

test: test.o rbtree.o
	gcc test.o rbtree.o -o test

main.o: main.c rbtree.h
	gcc $(gcc_opt) main.c -o main.o

rbtree.o: rbtree.c rbtree.h
	gcc $(gcc_opt) rbtree.c -o rbtree.o

test.o: test.c rbtree.h
	gcc $(gcc_opt) test.c -o test.o

clean:
	rm -rf *.o main test
