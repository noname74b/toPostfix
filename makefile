run: main
	.\start.exe
stack.o: stack.c stack.h
	gcc -c stack.c -o stack.o
main: poliz.c stack.o
	gcc poliz.c stack.o -o start