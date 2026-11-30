*This project has been created as part of the 42 curriculum by yabouayy.*

# get_next_line

## Description

`get_next_line` is a C function that returns one line from a file descriptor each time it is called.

```c
char	*get_next_line(int fd);
```

| Situation | Return value |
|---|---|
| A line was read | A newly allocated string, including the `\n` if there is one |
| Nothing left to read | `NULL` |
| Read or allocation error, invalid `fd`, `BUFFER_SIZE` of 0 | `NULL` |

The caller must `free()` every returned line.

The goal of the project is to practise static variables, dynamic memory and the `read()` system call.

- **Mandatory part:** reads from one file descriptor at a time.
- **Bonus part:** handles several file descriptors at the same time, using a single static variable.

## Instructions

### Files

| Part | Files |
|---|---|
| Mandatory | `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h` |
| Bonus | `get_next_line_bonus.c`, `get_next_line_bonus.h`, `get_next_line_utils_bonus.c` |

### Usage example

Create a `main.c` file:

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
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

### Compilation

Mandatory part:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
./gnl
```

Bonus part (include `get_next_line_bonus.h` in `main.c`):

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line_bonus.c get_next_line_utils_bonus.c -o gnl_bonus
./gnl_bonus
```

`BUFFER_SIZE` is the number of bytes requested by each `read()` call. If the `-D` flag is omitted, it defaults to 42.

## Algorithm

### Idea

`read()` returns blocks of bytes, not lines. One block may contain only a piece of a line, or several lines. Bytes that have been read but not yet returned are therefore saved between calls in a "stash".

### Steps of one call

1. **Read** (`read_until_newline`): while the stash contains no `\n`, read up to `BUFFER_SIZE` bytes into a temporary buffer and append them to the stash. Stop at end of file. On a read or allocation error, free everything and return `NULL`.
2. **Extract** (`extract_line`): copy the stash up to and including the first `\n` (or up to its end) into a new string. This is the returned line.
3. **Keep the rest:** copy the remaining characters into a new stash and free the old one.
4. **Clean up:** if nothing remains, free the stash so that no memory is kept for a finished file.

Example with `BUFFER_SIZE=4` and a file containing `ab\ncd`:

| Call | Read | Stash after reading | Returned | Stash kept |
|---|---|---|---|---|
| 1 | `ab\nc` | `ab\nc` | `ab\n` | `c` |
| 2 | `d`, then end of file | `cd` | `cd` | empty (freed) |
| 3 | end of file | empty | `NULL` | nothing |

### Multiple file descriptors (bonus)

The only static variable is the head of a linked list. Each node stores one file descriptor and its stash:

```c
typedef struct s_fd
{
	int			fd;
	char		*line;
	struct s_fd	*next;
}	t_fd;
```

- `find_fd` returns the node of the given `fd`, or creates it at the front of the list.
- `remove_fd` unlinks and frees the node when its stash is empty or an error occurs.

Reading from one file descriptor therefore never changes the saved data of another.

### Why this algorithm

- **Reads only what is needed:** reading stops as soon as the stash holds a complete line, instead of loading the whole file.
- **Works with small and large buffer sizes** (tested from 1 to 10,000,000), because a line is built from as many blocks as necessary.
- **Linked list instead of a fixed array:** no arbitrary limit on file descriptor values, and memory is used only for descriptors with pending data.
- **Trade-offs:** every append copies the whole stash, so very long lines combined with a very small `BUFFER_SIZE` are slow. Finding a node in the list takes time proportional to the number of open descriptors.

### Limitations

- Behaviour is undefined for binary files (a `\0` byte ends the string early) and if the file changes between calls.
- If you stop reading before the end of a file, its remaining stash stays allocated.

## Resources

- [File descriptor (Wikipedia)](https://en.wikipedia.org/wiki/File_descriptor)
- [Static Variables in C (geeksforgeeks)](https://www.geeksforgeeks.org/c/static-variables-in-c/)
- [man of read()](https://man7.org/linux/man-pages/man2/read.2.html)
- [man of open()](https://man7.org/linux/man-pages/man2/open.2.html)

### Use of AI

An AI assistant (Claude) was used to review the code (compilation, Norm, memory and edge-case tests), and to draft this README.
