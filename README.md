*This project has been created as part of the 42 curriculum by vbokotej*

## Description

The goal of this project is to recreate a simplified version of the standard C function `printf`.

The function `ft_printf` supports a limited set of format specifiers and prints formatted output to the standard output (`stdout`). It also returns the total number of characters printed, just like the original `printf`.

This project introduces **variadic functions** using `stdarg.h`, allowing functions to accept a variable number of arguments.

---

## Supported Conversions

The following format specifiers are implemented:

| Specifier | Description                            |
| --------- | -------------------------------------- |
| `%c`      | Print a single character               |
| `%s`      | Print a string                         |
| `%p`      | Print a pointer address in hexadecimal |
| `%d`      | Print a decimal integer                |
| `%i`      | Print an integer                       |
| `%u`      | Print an unsigned integer              |
| `%x`      | Print hexadecimal (lowercase)          |
| `%X`      | Print hexadecimal (uppercase)          |
| `%%`      | Print a percent sign                   |

---

## How It Works

The core function:

```c
int ft_printf(const char *format, ...);
```

### 1. Parsing the format string

The function reads the format string character by character:

```c
while (*format)
{
    if (*format == '%')
    {
        format++;
        total_length += handle_conversion(*format, args);
    }
    else
    {
        write(1, format, 1);
        total_length++;
    }
    format++;
}
```

* Normal characters are printed directly.
* When a `%` is found, the next character determines the conversion.

---

### 2. Handling conversions

Each format specifier is handled by a dispatcher:

```c
static int handle_conversion(char specifier, va_list args)
{
    if (specifier == 'c')
        return (ft_putchar(va_arg(args, int)));
    if (specifier == 's')
        return (ft_putstr(va_arg(args, char *)));
    if (specifier == 'd' || specifier == 'i')
        return (ft_putnbr(va_arg(args, int)));
    ...
}
```

This keeps the code modular and easy to extend.

---

### 3. Printing functions

Each type has its own function:

#### Example: printing integers

```c
int	ft_putnbr(int n)
{
	int		length;
	char	c;

	length = 0;
	if (n == -2147483648)
		return (write(1, "-2147483648", 11));
	if (n < 0)
	{
		length += write(1, "-", 1);
		n = -n;
	}
	if (n > 9)
	{
		length += ft_putnbr(n / 10);
		length += ft_putnbr(n % 10);
	}
	else
	{
		c = n + '0';
		length += write(1, &c, 1);
	}
	return (length);
}
```

This uses **recursion** to print digits from left to right.

---

#### Example: printing strings

```c
int	ft_putstr(char *str)
{
	int	length;

	length = 0;
	if (!str)
		str = "(null)";
	while (*str)
	{
		write(1, str, 1);
		str++;
		length++;
	}
	return (length);
}
```

Handles `NULL` safely by printing `(null)`.

---

#### Example: printing pointers

```c
int ft_putptr(void *pointer)
{
    if (!pointer)
        return (ft_putstr("(nil)"));
    write(1, "0x", 2);
    return (ft_putnbr_hexa_ptr((unsigned long)pointer));
}
```

---

## Compilation

Use the provided Makefile:

```bash
make
```

This will generate:

```
libftprintf.a
```

Available rules:

```bash
make        # compile library
make clean  # remove object files
make fclean # remove objects + library
make re     # rebuild everything
```

---

## Usage Example

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello %s!\n", "world");
    ft_printf("Number: %d\n", 42);
    ft_printf("Hex: %x\n", 255);
}
```

Output:

```
Hello world!
Number: 42
Hex: ff
```

---

## Edge Case Handling

The implementation correctly handles:

```c
ft_printf("%s\n", NULL);        // (null)
ft_printf("%d\n", -2147483648); // min int
ft_printf("%x\n", 0);           // 0
ft_printf("%p\n", NULL);        // (nil)
ft_printf("%%\n");              // %
```

---

## Design Choices

* **Modular structure**: each type has its own function
* **Recursion**: used for number printing
* **No dynamic memory allocation**: avoids leaks
* **Direct write() usage**: ensures full control over output

This makes the implementation simple, efficient, and easy to debug.

---

## Resources

* `man 3 printf`
* `man 3 stdarg`
* 42 documentation
* google

### AI Usage

AI was used as a support tool for:

* understanding edge cases
* reviewing code behavior
* improving documentation clarity

All logic and implementation were written and understood independently.

---
