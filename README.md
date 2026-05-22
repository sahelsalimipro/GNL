````markdown
*This activity has been created as part of the 42 curriculum by ssalimi.*

# Get Next Line

## Description

**Get Next Line** is a project from the 42 curriculum focused on file handling and memory management in C.

The objective is to implement a function named `get_next_line()` that reads and returns a file **one line at a time** from a file descriptor. Each call to the function returns the next available line, including the newline character (`\n`) when present.

This project introduces several important concepts:

- File descriptors
- Static variables
- Dynamic memory allocation
- Buffer management
- Reading files using `read()`
- Memory leak prevention
- Efficient string manipulation

The challenge is to create a function that works correctly regardless of the buffer size and handles different file contents while preserving unread data between function calls.

---

## Function Prototype

```c
char *get_next_line(int fd);
```

### Return values

- Returns the next line read from the file descriptor
- Returns `NULL` when EOF is reached or an error occurs

---

## Instructions

### Compilation

Compile the project using:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 *.c
```

You can test different buffer sizes:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 *.c
```

or:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=999 *.c
```

---

### Example Usage

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main(void)
{
    int fd;
    char *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    while ((line = get_next_line(fd)))
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

Run:

```bash
./a.out
```

---

## Algorithm Explanation and Justification

The implementation uses a **static buffer (stash)** that stores data read from the file descriptor but not yet returned.

### Step-by-step process

1. Allocate a temporary buffer of size `BUFFER_SIZE + 1`

2. Read data from the file descriptor:

```c
read(fd, buffer, BUFFER_SIZE);
```

3. Append the newly read content to a static storage variable (`stash`)

4. Continue reading until:

- A newline character (`\n`) is found
- End of file is reached

5. Extract one complete line from the stash

6. Return that line

7. Save the remaining content for the next function call

---

### Why use a static variable?

A regular local variable disappears after the function returns. Since `get_next_line()` is called multiple times, unread content would be lost.

Using a static variable allows the function to:

- Preserve leftover data between calls
- Avoid rereading previously processed bytes
- Keep track of the current reading position

This behavior makes the implementation both correct and efficient.

---

### Why this algorithm?

This approach was selected for several reasons:

#### Efficiency

The file is read progressively and previously processed content is reused.

#### Flexibility

The function works with:

- Small buffer sizes (`BUFFER_SIZE = 1`)
- Large buffer sizes
- Very long lines
- Files ending without a newline

#### Memory Management

Memory is allocated only when needed and should be freed correctly to avoid leaks.

#### Scalability

The same logic naturally extends to the bonus part where multiple file descriptors are handled simultaneously.

---

## Project Structure

Mandatory:

```text
.
├── get_next_line.c
├── get_next_line_utils.c
├── get_next_line.h
└── README.md
```

Bonus:

```text
.
├── get_next_line_bonus.c
├── get_next_line_bonus.h
└── get_next_line_utils_bonus.c
```

---

## Features

- Reads one line at a time
- Works with any `BUFFER_SIZE`
- Uses static memory persistence
- Dynamically allocates memory
- Prevents rereading processed content
- Bonus: supports multiple file descriptors

---

## Resources

Official documentation:

- `man 2 read`
- `man 2 open`
- `man 3 malloc`
- `man 3 free`

42 resources:

- 42 project subject PDF
- Peer evaluations and discussions

Articles and tutorials:

### Linux read() documentation

https://man7.org/linux/man-pages/man2/read.2.html

### Static variables in C

https://www.geeksforgeeks.org/static-variables-in-c/

### Dynamic memory allocation

https://www.tutorialspoint.com/cprogramming/c_dynamic_memory_allocation.htm

---

## AI Usage

AI tools were used only as assistance for documentation and learning support.

AI helped with:

- README formatting


AI was **not used to generate the implementation logic itself**. The code design, debugging process, and project understanding were completed manually.

---

## Notes

Each returned line is dynamically allocated.

The caller is responsible for freeing memory:

```c
free(line);
```

Failing to free the returned pointer after each call may cause memory leaks.
````
