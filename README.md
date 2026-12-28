*This project has been created as part of the 42 curriculum by kzin-min.*

# get_next_line

## Description

`get_next_line` is a C function that reads a file descriptor one line at a time.
Each call to `get_next_line(fd)` returns the next line from `fd`, including the
terminating newline character (`'\n'`) when one is present, or `NULL` when the
end of the file is reached or an error occurs.

The goal of the project is to practice:

- file descriptor I/O with `read`,
- dynamic memory management with `malloc` / `free` (no leaks, no invalid reads),
- managing state between function calls with a `static` variable,
- handling arbitrary input: files of any size, long lines, empty lines, and
  repeated calls on the same descriptor.

The implementation is split into:

| File | Role |
|---|---|
| `get_next_line.c` | Main logic: reading into a stash, extracting a line, moving the leftover bytes. |
| `get_next_line_utils.c` | Helpers: `ft_strlen`, `ft_chrstr`, `ft_strjoin_free`. |
| `get_next_line.h` | Prototypes and the default `BUFFER_SIZE` (23). |

## Instructions

### Compilation

The project is header-only from the build perspective: compile the two `.c`
files together with your own `main.c`.

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    get_next_line.c get_next_line_utils.c main.c -o gnl
```

`BUFFER_SIZE` can be overridden at compile time (e.g. `-D BUFFER_SIZE=1`,
`-D BUFFER_SIZE=1024`). If it is not defined, the header falls back to `23`.
`BUFFER_SIZE <= 0` is rejected at runtime: `get_next_line` returns `NULL`.

## Resources

### References

- `man 2 read`
- `man 3 malloc`, `man 3 free`
- 42 subject: *get_next_line*
- [File descriptor — Wikipedia](https://en.wikipedia.org/wiki/File_descriptor)

### AI usage

AI (a coding assistant) was used for the following tasks:

- drafting this `README.md`,
- explaining and reviewing the algorithm implemented in `get_next_line.c` and
  `get_next_line_utils.c` (especially the exponential buffer growth and the
  stash lifecycle),
- checking edge cases (empty files, `read` errors, `BUFFER_SIZE <= 0`, very
  long lines) against the written code.

## Algorithm: persistent stash with exponential read growth

### Overview

The function keeps a `static char *stash` across calls. The stash holds bytes
that have been read from the file descriptor but not yet returned to the
caller. Each call performs three steps:

1. **`read_to_stash`** — fill the stash until it contains a `'\n'` (or EOF).
2. **`extract_line`** — allocate and return the prefix of the stash up to and
   including the first `'\n'`.
3. **`move_stash`** — drop the consumed part of the stash and keep the
   remainder for the next call.

### Step 1 — `read_to_stash` (exponential growth)

The function reads in chunks. It starts with `size = BUFFER_SIZE` and doubles
`size` after every successful read:

```
chunk 1: BUFFER_SIZE bytes
chunk 2: 2 * BUFFER_SIZE bytes
chunk 3: 4 * BUFFER_SIZE bytes
...
```

For each chunk it:

- allocates `size + 1` bytes with `malloc`,
- calls `read(fd, buf, size)`,
- handles the three outcomes:
  - `n < 0` → free `buf` and `stash`, return `NULL` (I/O error),
  - `n == 0` → free `buf`, stop reading (EOF),
  - `n > 0` → null-terminate `buf`, append it to `stash` with
    `ft_strjoin_free`, then double `size`.

`ft_strjoin_free` concatenates the old stash and the new chunk into a freshly
allocated buffer and frees both inputs, so the stash is always a single
owned allocation and nothing is leaked on the success path.

The loop stops as soon as the stash contains a `'\n'` (checked with
`ft_chrstr`), so at most one line's worth of extra data is read.

### Step 2 — `extract_line`

Scans the stash from index 0 until `'\n'` or `'\0'`, then includes the `'\n'`
if present. It allocates `len + 1` bytes, copies the prefix, null-terminates,
and returns it. The caller now owns this string and is responsible for freeing
it.

### Step 3 — `move_stash`

Finds the first `'\n'` in the stash:

- If there is no `'\n'`, or the `'\n'` is the last character, the whole stash
  has been consumed → free it and set it to `NULL`.
- Otherwise, allocate `strlen(nl + 1) + 1` bytes, copy everything after the
  `'\n'` into it, free the old stash, and store the new remainder.

The remainder becomes the starting point of the next `get_next_line` call.

### Why exponential growth instead of a fixed chunk size?

The classic approach reads a fixed `BUFFER_SIZE` every time. That works, but
for a very long line (say, megabytes without a newline) it results in many
small `read` syscalls and many `realloc`-style concatenations. Doubling the
chunk size:

- **Reduces syscalls** for long lines: the number of `read` calls grows
  logarithmically with the line length instead of linearly.
- **Gives amortized O(n) copying.** Each `ft_strjoin_free` copies the current
  stash plus the new chunk. Because chunk sizes are geometrically increasing,
  the total amount of bytes copied while building a stash of length *n* is
  `B + 2B + 4B + ... ≈ 2n` — i.e. O(n) overall, O(1) amortized per byte.
- **Removes any hard upper bound on line length.** No line is "too long":
  the read size simply keeps doubling until the newline is found or EOF is
  reached.

The trade-off is peak memory: during a join, the old stash and the new chunk
coexist with the freshly allocated combined buffer, so peak usage is roughly
twice the current line size. Since both inputs are freed immediately inside
`ft_strjoin_free`, the excess is short-lived.