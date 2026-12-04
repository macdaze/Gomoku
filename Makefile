SHELL := /bin/zsh

Gomoku: main.o gomoku.o search.o Makefile
	time mpicxx -flto main.o search.o gomoku.o -o Gomoku

%.o: %.cpp Makefile
	time mpicxx -c -flto $< -o $@

.PHONY: run
run: Gomoku
	mpirun -np 1 Gomoku

.PHONY: debug
debug:
	lldb Gomoku

.PHONY: clean
clean:
	rm main.o
	rm search.o

.PHONY: cleanall
cleanall:
	rm main.o
	rm search.o
	rm Gomoku

