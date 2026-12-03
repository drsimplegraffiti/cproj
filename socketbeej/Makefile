# the general syntax:
# target: source files
# main — the target (the output you want to build).
# main.c — the prerequisite (the source file needed to build the target).
#
# $@ — target name, i.e. $@ = main
# $< — first prerequisite, $< = main.c
# Therefore: gcc -o $@ $< -Wall -Wextra
# Expands to: gcc -o main main.c -Wall -Wextra
#
# Variable    Meaning
# $@          Target name
# $<          First prerequisite
# $^          All prerequisites
# $?          Prerequisites newer than target
# $*          Stem matched by an implicit rule

# check make
# :set makeprg

main: main.c
	gcc -o $@ $< -Wall -Wextra

# Run the compiled program
.PHONY: run

run: main
	./main

# Remove the compiled executable
.PHONY: clean

clean:
	rm -f main
