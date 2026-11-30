# Collect all C source files and convert their extensions from .c to .o
VAR = ${patsubst %c,%o,${wildcard *.c}}

# Create the executable using all object files
a.out: ${VAR}
	gcc -o $@ $^

# Compile each C source file into an object file
%.o: %.c
	gcc -c $< -o $@

# Remove all object files and executable files
clean:
	rm -f *.o *.out