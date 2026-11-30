# 🧮 Arbitrary Precision Calculator (APC) in C

## 📌 Project Overview

The **Arbitrary Precision Calculator (APC)** is a command-line arithmetic engine developed in C that performs high-precision calculations on arbitrarily large integers. Standard hardware-backed integer types such as `int` (32-bit) and `long long int` (64-bit) suffer from fixed-width overflow when numbers exceed $2^{63}-1$ (~19 digits). APC eliminates this boundary by representing numbers dynamically as **Doubly Linked Lists**, where each node stores a single decimal digit (`0–9`).

Designed with a modular architecture, the application accepts two signed or unsigned operands and an arithmetic operator directly via command-line arguments. It performs thorough input validation, resolves sign and magnitude rules, executes digit-by-digit arithmetic algorithms (addition, subtraction, multiplication, and division), normalizes results by stripping redundant leading zeros, and safely deallocates dynamic memory.

---

## ✨ Key Features

- ➕ **Arbitrary-Length Addition (`+`):** Performs right-to-left digit summation starting from the Least Significant Digit (`tail1` and `tail2`) with continuous carry propagation (`carry = result / 10`). Automatically handles mixed-sign inputs (`+` with `-` or `-` with `+`) by comparing operand magnitudes and delegating to `subtraction()` when signs differ.
- ➖ **Arbitrary-Length Subtraction (`-`):** Computes exact differences using borrow handling and magnitude comparison (`compare_list()`). Ensures the smaller absolute magnitude is always subtracted from the larger magnitude to avoid negative intermediate borrow chains, then assigns the mathematically accurate output sign.
- ✖️ **Large-Integer Multiplication (`x` / `X`):** Multiplies massive integers of arbitrary digit lengths using doubly linked list operations, featuring short-circuit zero optimization (immediately returning `0` if either operand is zero) and XOR-style sign resolution (`sign1 != sign2`).
- ➗ **Long-Division Engine (`/`):** Implements integer division on huge numbers by bringing down dividend digits one by one into a running remainder list, stripping leading zeros, and counting repeated subtractions of the divisor. Includes explicit zero-division protection (`Division by zero is undefined`) as well as instant `0` and `1` fast paths when `dividend < divisor` or `dividend == divisor`.
- 🔣 **Comprehensive Sign & Normalization Handling:**
  - Supports explicit `+` and `-` prefixes on both operands.
  - Strips leading zeros during list creation (`createlist()`) and post-operation cleanup (`remove_leading_zeros()`).
  - Prevents formatting anomalies such as `-0` by verifying `!(headr->data == 0 && headr == tailr)` before printing a negative sign.
- 🛡️ **Robust Command-Line & Memory Validation:**
  - Enforces strict argument formatting (`Usage: ./a.out <operand1> <operator> <operand2>`).
  - Validates both operands independently (`isvalidate_operand()`) and reports granular diagnostics (`ERROR: Both operands are invalid.`, `ERROR: Operand 1 is invalid.`, `ERROR: Operand 2 is invalid.`, `ERROR: Invalid operator.`).
  - Checks `malloc()` return values across every node allocation and cleans up partial lists on failure (`Memory allocation failed`).

---

## 🏗️ System Architecture & Data Structures

### 1. Doubly Linked List Node (`Dlist`)
Each operand and intermediate/final result is stored in a bidirectional linked list:
- **Node Fields:** `int data` (stores a single digit `0–9`), `struct node *prev`, and `struct node *next`.
- **Dual-Pointer Traversal:**
  - **`head` (Most Significant Digit - MSD):** Used for left-to-right magnitude comparison (`compare_list()`), division digit extraction, leading-zero removal, and sequential console output (`print_result()`).
  - **`tail` (Least Significant Digit - LSD):** Used for right-to-left carry propagation in `addition()` and borrow propagation in `subtraction()`.

### 2. Sign & Magnitude Routing Matrix (`main.c`)
Before invoking core arithmetic routines, `main()` extracts `sign1` and `sign2` and runs `cmp = compare_list(head1, head2)` to compare absolute values:

| Operator | Sign Combination (`Op1`, `Op2`) | Magnitude Condition (`cmp`) | Underlying Routine Executed | Output Sign (`result_sign`) |
| :--- | :--- | :--- | :--- | :--- |
| **`+`** | `(+A) + (+B)` | Any | `addition(tail1, tail2)` | `+` |
| **`+`** | `(-A) + (-B)` | Any | `addition(tail1, tail2)` | `-` |
| **`+`** | `(+A) + (-B)` | `A >= B` (`cmp >= 0`) | `subtraction(tail1, tail2)` | `+` |
| **`+`** | `(+A) + (-B)` | `A < B` (`cmp < 0`) | `subtraction(tail2, tail1)` | `-` |
| **`+`** | `(-A) + (+B)` | `A >= B` (`cmp >= 0`) | `subtraction(tail1, tail2)` | `-` |
| **`+`** | `(-A) + (+B)` | `A < B` (`cmp < 0`) | `subtraction(tail2, tail1)` | `+` |
| **`-`** | `(+A) - (+B)` | `A > B` / `A < B` | `subtraction(larger, smaller)` | `+` if `A > B`, `-` if `A < B` |
| **`-`** | `(-A) - (-B)` | `A > B` / `A < B` | `subtraction(larger, smaller)` | `-` if `A > B`, `+` if `A < B` |
| **`-`** | `(+A) - (-B)` | Any | `addition(tail1, tail2)` | `+` |
| **`-`** | `(-A) - (+B)` | Any | `addition(tail1, tail2)` | `-` |
| **`x` / `X`** | `(±A) x (±B)` | Non-zero operands | `Multiplication(tail1, tail2)` | `+` if `sign1 == sign2`, else `-` |
| **`/`** | `(±A) / (±B)` | `B != 0` and `A > B` | `division(head1, head2)` | `+` if `sign1 == sign2`, else `-` |

---

## 🧩 Module-by-Module Breakdown

| File Name | Primary Function(s) | Detailed Responsibility |
| :--- | :--- | :--- |
| **`main.c`** | `main()` | Parses CLI arguments, validates operands/operators, prints formatted input echoes, evaluates sign/magnitude rules, invokes arithmetic modules, and prints the final signed result. |
| **`main.h`** | Header Declarations | Defines the `Dlist` structure, `SUCCESS` / `FAILURE` macros, standard library includes, and prototypes for all project modules. |
| **`validation.c`** | `isvalidate_operand()`, `isvalidate_operator()` | Verifies that operands contain optional `+`/`-` signs followed strictly by digits (`0–9`), and confirms operators match `+`, `-`, `x`, `X`, or `/`. |
| **`create_list.c`** | `createlist()` | Parses validated input strings, skips leading signs and redundant zeros (preserving a single `0` node if the entire number is zero), and builds a doubly linked list. |
| **`compare_list.c`** | `compare_list()` | Compares two doubly linked lists first by digit count (`len1` vs. `len2`) and then node-by-node from `head`, returning `1`, `-1`, or `0`. |
| **`addition.c`** | `addition()` | Traverses backward from `tail1` and `tail2`, sums corresponding digits plus `carry`, and prepends each result digit to `headr`. |
| **`subtraction.c`** | `subtraction()` | Traverses backward from `tail1` and `tail2`, handles digit borrowing when `digit1 < digit2`, and constructs the difference list. |
| **`multiolication.c`** | `Multiplication()` | Computes the product of two large doubly linked lists using digit-wise partial products, positional zero-shifting, and cumulative addition. |
| **`division.c`** | `division()` | Implements long division by building a running remainder list (`head3`/`tail3`), stripping leading zeros, repeatedly subtracting the divisor via `subtraction()`, and appending quotient digits via `insert_last()`. |
| **`insert_first.c`** | `insert_first()` | Dynamically allocates and prepends a new digit node at the `head` of a doubly linked list. |
| **`insert_last.c`** | `insert_last()` | Dynamically allocates and appends a new digit node at the `tail` of a doubly linked list. |
| **`delete_leading_zeros.c`** | `remove_leading_zeros()` | Frees leading `0` nodes from `head` while ensuring at least one node (`*head == *tail`) remains when the value is `0`. |
| **`delete_list.c`** | `delete_list()` | Iteratively frees every node in a doubly linked list and resets `head` and `tail` pointers to `NULL` to prevent dangling pointers and memory leaks. |
| **`print_result.c`** | `print_result()` | Traverses from `head` to `tail` and prints each stored digit sequentially to `stdout`. |

---

## 🛠️ Technologies & Concepts Used

- **Programming Language:** C (C99/C11 standard)
- **Core Data Structures:** Doubly Linked Lists (`Dlist`)
- **Memory Management:** Dynamic heap allocation (`malloc`, `free`) with defensive cleanup routines
- **Software Design:** Multi-file modular programming, header encapsulation, and CLI argument parsing (`argc`, `argv`)

---

## 🚀 Compilation & Execution Guide

### 1. Compile the Project
Compile all `.c` source files together using GCC:
```bash
gcc *.c -o apc

```
Arbitrary-Precision-Calculator/
│
├── main.c                     # Entry point, CLI validation, and sign/operation routing
├── main.h                     # Structure definitions, macros, and function prototypes
├── addition.c                 # Digit-by-digit arbitrary precision addition
├── subtraction.c              # Digit-by-digit arbitrary precision subtraction with borrow
├── multiolication.c           # Arbitrary precision multiplication logic
├── division.c                 # Long-division algorithm using iterative remainder subtraction
├── compare_list.c             # Magnitude comparison between two doubly linked lists
├── create_list.c              # String-to-Dlist parser with leading-zero skipping
├── delete_leading_zeros.c     # Normalizes lists by freeing leading zero nodes
├── delete_list.c              # Frees all allocated nodes in a doubly linked list
├── insert_first.c             # Prepends a digit node at the head of a list
├── insert_last.c              # Appends a digit node at the tail of a list
├── print_result.c             # Prints list digits sequentially from head to tail
├── validation.c               # Validates command-line operands and arithmetic operators
├── README.md                  # Project documentation
│
└── .gitignore                 # Excludes compiled binaries (a.out, apc) and object files
```
