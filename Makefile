gcc_opt = -std=c99 -pedantic -Wimplicit-function-declaration -Wreturn-type -Wformat -g -c

all: finalproject.zip main 

# put the git log in there too
finalproject.zip: Makefile *.c *.h
	zip finalproject.zip Makefile *.c *.h

main: main.o rbtree.o
	gcc main.o rbtree.o -o main

main.o: main.c rbtree.h
	gcc $(gcc_opt) main.c -o main.o

rbtree.o: rbtree.c rbtree.h
	gcc $(gcc_opt) rbtree.c -o rbtree.o

clean:
	rm -rf *.o main
