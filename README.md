# Arbitrary Precision Calculator (APC)

## Description
A command-line Arbitrary Precision Calculator developed in C using Doubly Linked Lists. It performs arithmetic operations on large integers beyond the range of standard C data types.

## Features
- Addition (+)
- Subtraction (-)
- Multiplication (x)
- Division (/)
- Supports positive and negative numbers
- Handles large integers
- Displays numbers with comma separators
- Division-by-zero error handling

## Technologies Used
- C Programming
- Doubly Linked List
- Data Structures
- Linux

## Project Structure
```text
Arbitrary-Precision-Calculator/
├── main.c
├── apc.h
├── list.c
├── addition.c
├── subtraction.c
├── multiplication.c
├── division.c
└── Makefile
```

## Compilation
```bash
make
```

## Execution
```bash
./apc 12345678901234567890 + 98765432109876543210
```

## Sample Output
```text
Answer : 111,111,111,111,111,111,100
```

## Supported Operations
| Operation | Operator |
|---|---|
| Addition | + |
| Subtraction | - |
| Multiplication | x |
| Division | / |

## Author
Varsha M
