# printf

A custom implementation of the C `printf` function.

## Function

`_printf` prints formatted output to the standard output.

It processes a format string and replaces supported conversion specifiers with their corresponding arguments.

## Supported Conversion Specifiers

| Specifier | Description | Example | Output |
|---|---|---|---|
| `%c` | Character | `_printf("%c", 'A');` | `A` |
| `%s` | String | `_printf("%s", "Hello");` | `Hello` |
| `%d` | Signed decimal integer | `_printf("%d", -42);` | `-42` |
| `%i` | Signed integer | `_printf("%i", 42);` | `42` |
| `%b` | Binary | `_printf("%b", 5u);` | `101` |
| `%u` | Unsigned decimal | `_printf("%u", 42u);` | `42` |
| `%o` | Unsigned octal | `_printf("%o", 8u);` | `10` |
| `%x` | Lowercase hexadecimal | `_printf("%x", 255u);` | `ff` |
| `%X` | Uppercase hexadecimal | `_printf("%X", 255u);` | `FF` |
| `%%` | Percent sign | `_printf("100%%");` | `100%` |

## Usage Example

Create a test file named `main.c`:

```c
#include "main.h"

int main(void)
{
    _printf("Name: %s, grade: %d%%, letter: %c\n", "Sara", 95, 'A');
    _printf("Binary: %b, octal: %o, hex: %x\n", 10u, 10u, 255u);

    return (0);
}
```

Expected output:

```text
Name: Sara, grade: 95%, letter: A
Binary: 1010, octal: 12, hex: ff
```

## Compilation

Compile the project with the test `main.c` file:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 _printf.c main.c -o test_printf
```

Run the program:

```bash
./test_printf
```

The test `main.c` file is not included in this repository. It should be created separately for testing.

## Format String Parsing and Specifier Resolution

The `_printf` function processes the format string one character at a time.

When it encounters the `%` character, it checks the next character to identify the conversion specifier.

The `print_format` function uses conditional statements to select the appropriate printing function.

The implementation uses `va_list`, `va_start`, and `va_end` to handle a variable number of arguments.

The `print_number` function converts integers into different number bases. It stores digits in a buffer and reverses their order before printing.

For negative signed integers, the implementation handles the minimum integer value without directly negating it, avoiding signed integer overflow.

## Special Cases and Limitations

- A NULL format string returns `-1`.
- A NULL string argument is printed as `(null)`.
- An unsupported conversion specifier is printed as it appears in the format string.
- A trailing `%` returns `-1`.
- The implementation supports only the conversion specifiers listed above.
- Flags, field width, precision, and length modifiers are not supported.
- The implementation does not include a retry mechanism for partial writes.

## Testing Notes

The usage example above provides manual test cases for the supported conversion specifiers.

Additional cases worth checking include:

- Empty strings.
- NULL string arguments.
- Negative integers.
- The minimum signed integer value.
- Unsupported conversion specifiers.
- A trailing `%`.

No automated test suite or test `main.c` file is included in this repository.

## AI-Assisted Code Review

As part of the AI-Assisted Code Reviewer project, this implementation was reviewed with a focus on **Format String Parsing & Specifier Resolution**.

The review examines how the format string is processed, how conversion specifiers are identified, and how arguments are handled.

### Review Documentation

1. **Technical Article:** [Read the article](docs/AI_REVIEW_ARTICLE.md)
2. **AI Prompt and Technical Review:** [Read the review](docs/AI_PROMPT_AND_REVIEW.md)
3. **Critical Evaluation:** [Read the evaluation](docs/CRITICAL_EVALUATION.md)

The original AI response was not saved. Therefore, the technical review was prepared again and is clearly identified as a reconstructed analysis, not the original response.

**LinkedIn Article:** [Read on LinkedIn](https://www.linkedin.com/posts/ibtsam-al-zuayer-44406319b_im-happy-to-share-my-reflections-on-ugcPost-7540562705036783616-TMVl/)
