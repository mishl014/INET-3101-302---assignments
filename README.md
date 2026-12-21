# Module 2 Solution

## Problem Statement
Write a C program that tests a function named `to_base_n()` which takes two arguments: a decimal (base-10) integer and a target base between 2 and 16. The program must convert and print the integer in the target base, display an error message for any base outside the 2–16 range, add standard prefixes (`0` for octal and `0x` for hexadecimal), and map remainders 10–15 to the custom symbol alphabet (`!`, `@`, `#`, `$`, `%`, `^`).

## Describe the Solution
This program adapts the recursive approach from `binary.c`. In `main()`, a `while` loop reads the unsigned integer and target base from the user until non-numeric input (`q`) is entered. It validates that the base is between 2 and 16, prints the required `0` (base 8) or `0x` (base 16) prefix, and calls `to_base_n(number, base)`. Inside `to_base_n()`, the remainder is calculated with `n % base`, the function calls itself recursively with `n / base` while `n >= base`, and then prints the corresponding character from the lookup string `"0123456789!@#$%^"` as the recursion unwinds.

**Pros:**
- Uses a simple character array (`digits[]`) to map remainders 10–15 cleanly without lengthy `if/else` or `switch` statements.
- Recursion naturally prints the converted digits in the correct left-to-right order without needing to reverse a buffer.
- Input validation prevents invalid bases from causing incorrect output or infinite recursion.

**Cons:**
- Only accepts non-negative integers (`unsigned long`).
- Very large values in base 2 could produce deep recursion, whereas an iterative loop using an array would use constant call-stack space.
- 
