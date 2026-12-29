Reviewing a Custom printf Implementation with AI: A Critical Look at Format String Parsing

1. Introduction
As part of my software engineering learning journey, I worked on reviewing a custom implementation of the C printf function.

The goal of this task was to use AI as a code reviewer, understand its feedback, and critically evaluate its observations rather than accepting every suggestion automatically.

This review focused on understanding the existing implementation, identifying potential issues, and evaluating how useful AI can be when reviewing low-level C code.

The review was based on the available project files: main.h, _printf.c, and README.md.

2. Focus Area: Format String Parsing & Specifier Resolution
I selected Format String Parsing & Specifier Resolution as my main focus area.

This part of the implementation is responsible for reading the format string, identifying conversion specifiers, and deciding how each argument should be processed.

In the project, the _printf function loops through the format string. When it encounters %, it calls print_format, which checks the next character and selects the appropriate handler.

The implementation supports these specifiers:

%c – Character
%s – String
%d and %i – Signed integers
%b – Binary
%u – Unsigned integers
%o – Octal
%x and %X – Hexadecimal
%% – Percent sign

Understanding this process is important because incorrect parsing can affect output correctness and argument handling.

3. AI Prompt
I used the following prompt to request a review of the available source code:

"Act as a senior C software engineer and code reviewer. Review the provided custom printf implementation and its header and README files. Do not rewrite, optimize, or modify the code. Provide feedback on the following areas:

Code structure and readability.
Logical correctness and function responsibilities.
Memory safety and low-level C concerns.
Edge cases and possible undefined behavior.
Efficiency and overall architecture.

Pay special attention to Format String Parsing & Specifier Resolution. Examine how the format string is processed, how conversion specifiers are identified, how unsupported specifiers are handled, and how variadic arguments are passed between functions.

For every finding, explain the technical reason and distinguish confirmed issues from potential concerns. Do not assume that a limitation is a bug if it may be an intentional project requirement. Provide a clear review without changing the implementation."

4. Summary of AI Feedback
The AI review highlighted several points about the implementation.

First, the code has a clear division of responsibilities. The _printf function manages the main loop, while print_format handles conversion specifiers. Separate helper functions process characters, strings, and numbers.

Second, the parser handles the supported specifiers through conditional checks. It also handles the %% conversion and provides a fallback for unsupported specifiers.

The review also identified areas that deserve attention:

The README does not document all the conversion specifiers supported by the implementation.
Passing va_list between multiple functions requires careful consideration because its behavior can depend on its implementation and how it is used.
The implementation checks for negative write results, but it does not handle a positive short write by attempting to write the remaining bytes.
The main output loop writes ordinary characters individually, which may affect efficiency for longer format strings.
The implementation does not support additional formatting features such as field width, precision, or flags.

These observations provided useful points for further technical analysis.

5. Critical Evaluation of AI Feedback
Not every observation from AI should be treated as a confirmed defect. I evaluated the feedback based on the actual code and the requirements of the project.

Correct and useful observations

The documentation mismatch is valid. The implementation supports more conversion specifiers than the README currently describes. This is a documentation issue rather than proof of a problem in the parsing logic.

The observation about individual write calls is also useful. Writing ordinary characters one at a time can be less efficient than using a buffer.

Similarly, checking only for negative return values from write does not guarantee that every requested byte was written. A positive return value can indicate that fewer bytes were written than requested.

Observations requiring further verification

The va_list concern needs careful analysis. Its behavior is not identical across all C implementations and platforms. Passing and consuming a va_list through multiple function calls requires attention to the C standard's rules. Therefore, this point should not be described as a confirmed bug without further verification.

Limitations rather than confirmed bugs

The absence of field width, precision, and formatting flags limits the functionality compared with the standard printf. However, these features should only be considered defects if they are required by the project specifications.

The same applies to unsupported conversion specifiers. A custom implementation is not necessarily expected to support every feature of the standard library function.

Overall, the AI feedback was useful for identifying areas that deserved investigation, but technical judgment was still necessary to classify each observation correctly.

6. Reflection on AI as a Code Reviewer
Using AI as a code reviewer helped me look at the implementation from different technical perspectives.

One of its strengths was identifying areas that could be overlooked during a normal code review, especially documentation consistency, output handling, and low-level C considerations.

However, AI also has limitations. It may identify a possible concern without proving that it is an actual defect. It may also describe missing features as problems without considering the original project requirements.

This is particularly important in C programming, where details such as pointers, memory management, variadic arguments, and system calls require precise technical understanding.

I learned that AI feedback should be treated as a starting point for investigation, not as a final technical decision.

7. Conclusion
This experience showed me that AI can be a useful assistant when reviewing low-level C code, especially for identifying potential risks and encouraging deeper investigation.

However, trusting AI without verification can lead to incorrect conclusions.

For systems programming, I believe AI should support the developer's reasoning, while the final decisions must be based on the C language rules, project requirements, testing, and technical understanding.

The most important lesson I learned is that good code review is not just about finding issues; it is about understanding why something is an issue and whether the evidence supports that conclusion.
