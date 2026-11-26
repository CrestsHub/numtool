numtool:
	gcc -Wall -Wextra -std=c11 main.c parser.c math_utils.c -o numtool
clean:
	rm -f numtool