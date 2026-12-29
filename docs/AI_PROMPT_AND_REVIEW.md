# AI Prompt and Code Review

## 1. Original AI Prompt

The following prompt was included in my LinkedIn article and used as the basis for the code review:

> Act as a senior C software engineer and code reviewer. Review the provided custom printf implementation and its header and README files. Do not rewrite, optimize, or modify the code. Provide feedback on the following areas:
>
> 1. Code structure and readability.
> 2. Logical correctness and function responsibilities.
> 3. Memory safety and low-level C concerns.
> 4. Edge cases and possible undefined behavior.
> 5. Efficiency and overall architecture.
>
> Pay special attention to Format String Parsing & Specifier Resolution. Examine how the format string is processed, how conversion specifiers are identified, how unsupported specifiers are handled, and how variadic arguments are passed between functions.
>
> For every finding, explain the technical reason and distinguish confirmed issues from potential concerns. Do not assume that a limitation is a bug if it may be an intentional project requirement. Provide a clear review without changing the implementation.

## 2. Documentation Note

The original AI response was not saved. Therefore, the review below is a newly prepared technical review based on the available project files.

It is not presented as the original AI response. It was prepared to recover the technical analysis and document the findings transparently.

## 3. Scope of the Review

The review examined the following files:

- `_printf.c`
- `main.h`
- `README.md`

The selected focus area was **Format String Parsing & Specifier Resolution**.

## 4. Code Review Findings

### 4.1 Code Structure and Responsibilities

The implementation separates the work into helper functions:

- `_printf`: Iterates through the format string and manages the argument list.
- `print_format`: Identifies conversion specifiers and selects the corresponding handler.
- `print_char`: Prints a character.
- `print_string`: Prints a string and handles NULL strings.
- `print_number`: Converts and prints numeric values in different bases.

This separation makes the implementation easier to read and understand.

### 4.2 Format String Parsing

The `_printf` function reads the format string one character at a time.

When it encounters `%`, it calls `print_format`, which checks the next character using conditional statements.

For example, when the format contains `%d`, `print_format` selects `print_number` with base 10 and signed-number handling enabled.

The implementation supports:

- `%c`: Character
- `%s`: String
- `%d` and `%i`: Signed decimal integers
- `%b`: Binary
- `%u`: Unsigned decimal integers
- `%o`: Octal
- `%x` and `%X`: Hexadecimal
- `%%`: Percent sign

The dispatcher uses sequential conditional checks rather than function pointers.

### 4.3 Unsupported Conversion Specifiers

For an unsupported specifier such as `%q`, `print_format` writes the percent character without advancing the format index.

The main loop then processes `q` as an ordinary character.

Consequently, the output is `%q`.

This behavior should be compared with the project requirements before classifying it as a defect.

### 4.4 Variadic Argument Handling

The implementation uses `va_list` and `va_arg` to retrieve arguments according to their conversion specifiers.

The argument list is passed from `_printf` to `print_format`, and then to helper functions such as `print_number` and `print_string`.

This deserves careful attention because the C standard specifies restrictions on using a `va_list` after it has been passed to another function that consumes it with `va_arg`.

The portability and correctness of this approach should be verified against the target compiler and platform. It should not be described as a confirmed runtime failure without further testing.

### 4.5 Output Handling

The implementation uses the `write` system call.

It checks whether `write` returns a negative value and reports failure by returning `-1`.

However, it does not retry when `write` returns a positive value smaller than the requested number of bytes. This is a potential output-handling limitation, particularly for string and number output.

Ordinary characters are also written individually, which may be less efficient for long format strings.

### 4.6 Numeric Conversion and Edge Cases

The `print_number` function supports decimal, binary, octal, and hexadecimal output.

For negative signed integers, it uses:

`-(n + 1)` followed by an unsigned increment.

This approach avoids directly negating the minimum signed integer value, which could cause signed integer overflow.

The function also reverses the generated digits in its buffer before writing them.

### 4.7 Documentation

The original README documented only `%c`, `%s`, and `%%`, while the implementation supports additional numeric conversions.

This is a confirmed documentation mismatch.

The README should describe all implemented conversion specifiers and explain how to compile and test the project using an appropriate test `main.c` file.

## 5. Overall Assessment

The implementation has a clear division of responsibilities and supports several useful conversion specifiers.

The main areas that deserve further attention are:

- Accurate documentation of supported conversions.
- Careful handling and portability of `va_list`.
- Handling partial writes.
- Efficiency of writing ordinary characters individually.
- Explicit testing of unsupported specifiers and edge cases.

Not every limitation is necessarily a defect. The final assessment must consider the project requirements and actual test results.

## 6. Review Integrity Statement

This document contains the original prompt reproduced from my published article and a newly prepared technical review based on the available source code.

The original AI response was not retained, and the new review is not claimed to be a copy of that missing response.
