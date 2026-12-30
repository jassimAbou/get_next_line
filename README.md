*This project has been created as part of the 42 / 1337 curriculum by jaboulka.*

# get_next_line

## Description

**get_next_line** is a C function that reads a file descriptor line by line. Each call returns the next line read from the given file descriptor, including the terminating newline character (`\n`) if present, or `NULL` when there is nothing left to read or an error occurs.

The **bonus** part extends the function to handle multiple file descriptors simultaneously without losing the reading state of each descriptor between calls.

### Key Features
- Reads dynamically using a compile-time `BUFFER_SIZE` macro (defaults to `42`).
- Preserves unread bytes across calls using a `static` buffer (`locker`).
- Bonus version manages up to `1024` independent file descriptors.

---

## Project Structure

```text
.
├── get_next_line.c
├── get_next_line.h
├── get_next_line_utils.c
├── get_next_line_bonus.c
├── get_next_line_bonus.h
└── get_next_line_utils_bonus.c
```

---

## Instructions

### Compilation

Compile the **mandatory** files with your own `main.c` test file:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

Compile the **bonus** files with your own `main.c` test file:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c
```

> You can change `BUFFER_SIZE` to any positive integer (e.g., `1`, `42`, `1024`, `100000`). If omitted, it defaults to `42` in the header file.

### Usage Example

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	return (0);
}
```
---

## Algorithm & Data Structure

The implementation relies on a persistent `static` stash (`locker` in mandatory, `locker[1024]` in bonus) and three core steps:

1. **`read_to_nl(fd, locker)`** — Allocates a temporary buffer of size `(size_t)BUFFER_SIZE + 1` and repeatedly calls `read()` until either a `\n` is found in `locker`, EOF (`0`) is reached, or an error (`-1`) occurs. Each chunk is appended to `locker` using `strjoin_gnl`, which frees the previous locker.
2. **`get_line_in_locker(locker)`** — Extracts and allocates the next line from `locker` up to and including `\n` (or up to `\0` at EOF if the last line has no trailing newline).
3. **`to_new_locker(locker)`** — Copies any remaining bytes after the first `\n` into a newly allocated buffer, frees the old `locker`, and returns the updated stash (or `NULL` if no newline remains).

### Bonus: Multiple File Descriptors
The bonus version uses `static char *locker[1024];` so each file descriptor stores its own heap-allocated stash independently. Out-of-bounds descriptors (`fd < 0 || fd >= 1024`) and invalid buffer sizes (`BUFFER_SIZE <= 0`) safely return `NULL`.

---

## Resources

- `man 2 read` — Read from a file descriptor
- `man 2 open` — Open and possibly create a file
- `man 3 malloc` / `man 3 free` — Dynamic memory allocation
- `ulimit -n` / `man 2 getrlimit` — Per-process file descriptor limits on Linux