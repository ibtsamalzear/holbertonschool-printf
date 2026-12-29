# printf

This project is a custom implementation of the C `printf` function.

## Function

`_printf` - prints formatted output to the standard output.

## Supported Conversion Specifiers

- `%c`: Character
- `%s`: String
- `%d`: Signed decimal integer
- `%i`: Signed integer
- `%b`: Binary
- `%u`: Unsigned decimal integer
- `%o`: Unsigned octal
- `%x`: Unsigned hexadecimal (lowercase)
- `%X`: Unsigned hexadecimal (uppercase)
- `%%`: Percent sign

## AI-Assisted Code Review

As part of the AI-Assisted Code Reviewer project, this implementation was reviewed with a focus on **Format String Parsing & Specifier Resolution**.

The review examines how the format string is processed, how conversion specifiers are identified, and how arguments are handled.

**Read the full technical article:**

[Reviewing a Custom printf Implementation with AI](docs/AI_REVIEW_ARTICLE.md)

**LinkedIn article:** [Read on LinkedIn](https://www.linkedin.com/posts/ibtsam-al-zuayer-44406319b_im-happy-to-share-my-reflections-on-using-ugcPost-7540562705036783616-TMVl/)

## Compilation

Compile the project with a test `main.c` file:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c
```

The test `main.c` file is not included in this repository.

