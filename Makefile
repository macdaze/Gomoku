SHELL := /bin/zsh

Gomoku: main.cpp gomoku.hpp Makefile
	time mpicxx main.cpp -o Gomoku

.PHONY: run
run: Gomoku
	mpirun -np 1 Gomoku

.PHONY: debug
debug:
	lldb Gomoku

.PHONY: clean
clean:
	rm Gomoku

