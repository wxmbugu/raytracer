.PHONY: build run open clean
build:
	gcc -g -Wall main.c src/* -o main -lm  
run:
	./main > image.ppm
open:
	feh image.ppm
clean:
	rm main image.ppm
