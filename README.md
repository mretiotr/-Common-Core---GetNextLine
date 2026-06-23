*This project has been created as part of the 42 curriculum by ashkoza*
# Description
This project implements a version of the `get_next_line` function in C.  
Its goal is to read a file or standard input line by line, handling large files efficiently.  
It manages dynamic memory to ensure correctness even with small `BUFFER_SIZE` values or files without newlines.

# Instructions
1. **Compilation**  
   ```bash
   gcc -Wall -Wextra -Werror -D BUFFER_SIZE=<size> get_next_line.c main.c -o gnl
   ```
Replace <size> with the desired buffer size (e.g., 1, 42, 10000000).

2. **Execution**
   ```bash
   ./gnl
   ```

# Resources
42 get_next_line subject
https://github.com/Tripouille/gnlTester - for testing the code

### AI usage:
AI was used to:

Debug memory leaks and segmentation faults
Optimize buffer handling and dynamic string appending
Brainstorm ideas

# Detailed Explenation
The main idea behind this solution is that the buffer which is read, needs to persist between funcion calls. This means that we have to use a static variable to store that information.
At first we read from the input source the given buffer size of characters and we store it into a static string. We do this until we have found a new line or reached the end of file. After this, we need to iterate the string and pass the part up to the new line (including it), to a string which will be returned as the line which is to be the output.
After this we need to remove that line from the buffer, and if there are no new lines left, we read from the input again and repeat the loop.

In this code, the size of the strings used is allocated dinamically and also freed in case of errors. It can also handle large buffer sizes by allocating the buffer in the stack.