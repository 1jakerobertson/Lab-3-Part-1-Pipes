# Makefile

pipes_proc1: pipes_processes1.c
	gcc pipes_processes1.c -Wall -std=c99 -pedantic -o pipes_proc1
	./pipes_proc1

pipes_proc2: pipes_processes2.c
	gcc pipes_processes2.c -Wall -std=c99 -pedantic -o pipes_proc2
	./pipes_proc2
