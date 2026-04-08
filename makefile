run: la2
	./la2
la2:la2.c stack.o numbers.o
	gcc la2.c -o la2 -fsanitize=address

