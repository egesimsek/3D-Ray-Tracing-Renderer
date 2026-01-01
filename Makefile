# compiler and flags
CC = gcc                      # the c compiler to use
CFLAGS = -Wall -Wextra -Werror -std=c11  # compilation flags for warnings and c standard
LDFLAGS = -lm                # linker flags (e.g., linking the math library)

# source files
SRC = src/assg.c src/vector.c src/spheres.c src/color.c  # list of source files to compile

# object files
OBJS = $(SRC:.c=.o)          # generate corresponding object files from source files

# executables
MS1_EXEC = MS1_assg          # executable for milestone 1
MS2_EXEC = MS2_assg          # executable for milestone 2
FS_EXEC = FS_assg            # executable for final submission

# preprocessor macros
MS1_MACRO = -DMS1            # define macro for milestone 1
MS2_MACRO = -DMS2            # define macro for milestone 2
FS_MACRO = -DFS              # define macro for final submission

# default target: builds all executables and cleans up object files
all: $(MS1_EXEC) $(MS2_EXEC) $(FS_EXEC)
	# remove intermediate object files after building executables
	rm -f $(OBJS)

# rule for creating ms1_assg executable
$(MS1_EXEC): $(OBJS)
	# link object files into the ms1 executable with appropriate flags and macros
	$(CC) $(OBJS) $(LDFLAGS) $(CFLAGS) $(MS1_MACRO) -o $@

# rule for creating ms2_assg executable
$(MS2_EXEC): $(OBJS)
	# link object files into the ms2 executable with appropriate flags and macros
	$(CC) $(OBJS) $(LDFLAGS) $(CFLAGS) $(MS2_MACRO) -o $@

# rule for creating fs_assg executable
$(FS_EXEC): $(OBJS)
	# link object files into the fs executable with appropriate flags and macros
	$(CC) $(OBJS) $(LDFLAGS) $(CFLAGS) $(FS_MACRO) -o $@

# rule for compiling object files from source files
%.o: %.c
	# compile each source file into an object file using the compiler and flags
	$(CC) $(CFLAGS) -c $< -o $@

# clean target to remove all intermediate and output files
clean:
	# delete all object files and executables
	rm -f $(OBJS) $(MS1_EXEC) $(MS2_EXEC) $(FS_EXEC)

# ensure 'all' and 'clean' targets are treated as special targets and not files
.PHONY: all clean
