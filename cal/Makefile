main: main.c
	gcc -std=c17 -Wall -Wextra -Wpedantic -Werror -g main.c -o main

# Run the compiled program
.PHONY: run

run: main
	./main

# Remove the compiled executable
.PHONY: clean

clean:
	rm -f main
