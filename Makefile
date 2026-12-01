.PHONY: build run open
build:
	gcc -g -Wall main.c src/* -o main -lm  
run:
	./main > image.ppm
open:
	feh image.ppm
