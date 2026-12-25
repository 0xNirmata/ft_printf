# ft_printf

English | [Français](README.fr.md)

A C static library that provides `ft_printf`, a reimplementation of part of `printf` that writes to standard output.

## Context

This is a project from the 42 curriculum. The build produces `libftprintf.a`, to be linked into other C programs.

## How it works

`ft_printf` reads the format string one character at a time. An ordinary character is written as is. After a `%`, the next character selects how the next variadic argument, read with `va_arg`, is printed.

| Conversion | Output                                           |
| ---------- | ------------------------------------------------ |
| `%c`       | one character                                    |
| `%s`       | a string, or `(null)` for a null pointer         |
| `%p`       | an address as `0x...`, or `(nil)` for a null one |
| `%d`, `%i` | a signed decimal integer                         |
| `%u`       | an unsigned decimal integer                      |
| `%x`, `%X` | hexadecimal, in lowercase or uppercase           |
| `%%`       | a percent sign                                   |

Flags, field width and precision are not parsed.

Decimal numbers are printed recursively: the leading digits first, then the last one. Hexadecimal digits are produced by repeated division by 16, stored in a buffer and written in reverse order.

All output goes through `write`. Each helper counts the characters written, and `ft_printf` returns the total, or -1 if the format string is null.

## Dependencies

- A C compiler available as `cc`
- `make`
- `ar`

## Build and usage

```sh
make
```

`make clean` removes the object files, `make fclean` also removes the library, and `make re` rebuilds from scratch.

To use the library, save this program as `main.c` at the root of the repository:

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("%s %c %d %i %u\n", "abc", 'z', -42, 42, 42);
	ft_printf("%x %X %%\n", 255, 255);
	ft_printf("%s %p\n", (char *)0, (void *)0);
	ft_printf("%d\n", len);
	return (0);
}
```

Compile it against the library and run it:

```sh
cc -Wall -Wextra -Werror main.c libftprintf.a -o demo
./demo
```

It prints each kind of conversion, the two null cases, then the length returned by the first call:

```text
abc z -42 42 42
ff FF %
(null) (nil)
16
```
