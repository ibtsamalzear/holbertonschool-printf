
#include "main.h"

/**
 * print_char - prints a character
 * @args: va_list containing the character
 *
 * Return: number of characters printed
 */
static int print_char(va_list args)
{
	char c;

	c = (char)va_arg(args, int);
	return (write(1, &c, 1));
}

/**
 * print_string - prints a string
 * @args: va_list containing the string
 *
 * Return: number of characters printed
 */
static int print_string(va_list args)
{
	char *str;
	int count;

	str = va_arg(args, char *);
	if (str == NULL)
		str = "(null)";
	count = 0;
	while (str[count] != '\0')
		count++;
	return (write(1, str, count));
}

/**
 * print_format - handles format specifiers
 * @format: format string
 * @args: arguments list
 * @i: current position in format
 *
 * Return: number of characters printed
 */
static int print_format(const char *format, va_list args, int *i)
{
	if (format[*i + 1] == 'c')
	{
		(*i)++;
		return (print_char(args));
	}
	if (format[*i + 1] == 's')
	{
		(*i)++;
		return (print_string(args));
	}
	if (format[*i + 1] == '%')
	{
		(*i)++;
		return (write(1, "%", 1));
	}
	return (write(1, &format[*i], 1));
}

/**
 * _printf - produces output according to a format
 * @format: string containing the format
 *
 * Return: number of characters printed, or -1 on failure
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count, written;

	if (format == NULL)
		return (-1);
	va_start(args, format);
	count = 0;
	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] == '%' && format[i + 1] == '\0')
		{
			va_end(args);
			return (-1);
		}
		if (format[i] == '%')
			written = print_format(format, args, &i);
		else
			written = write(1, &format[i], 1);
		if (written < 0)
		{
			va_end(args);
			return (-1);
		}
		count += written;
	}
	va_end(args);
	return (count);
}

