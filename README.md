# Bannari Amman Institute of Technology

**Sathyamangalam, Tamil Nadu**  
**Department of [Department Name]**

## 26GE005 Problem Solving Using C

### Mini Project Report

# FUNCTION-BASED SCIENTIFIC CALCULATOR

**using Functions, Structures and File Handling in C**

## Submitted by

| No. | Name of the student | Register number |
|---:|---|---:|
| 1 | SARAN A | 7376261CS377 |
| 2 | SARAN G | 7376261CS378 |
| 3 | SAISRIRAM S | 7376261CS360 |

**Team number:** [Team no.]  
**Course faculty:** [Faculty name]  
**Academic year:** 2026–27 | **Semester I**  
**Date of submission:** 26.12.2026

---

<p align="center">
  <img src="assets/Function-Based Scientific Calculator Infographic.png"
       alt="Function-Based Scientific Calculator infographic"
       width="900">
</p>

## 1. Abstract

This mini project is a menu-driven scientific calculator written in C. It performs arithmetic, power,
square root, trigonometric, logarithmic and factorial operations. Each calculation is held in a
structure, and successful results are saved in a binary file so that the history remains available after
the program is closed. The program is split into functions, validates its input and reports
mathematical and file-opening errors.

## 2. Introduction

### 2.1 Problem statement

Basic calculators cannot evaluate many of the functions needed in science and engineering courses,
and they often keep no lasting record of earlier results. A simple program is needed that performs
these operations, rejects invalid input and stores a history.

### 2.2 Objectives

- To perform scientific operations through a menu-driven interface.
- To build the program as small reusable functions.
- To store the calculation history permanently in a binary file.
- To handle errors such as division by zero and invalid input.

### 2.3 Scope and limitations

The calculator performs one operation at a time on real numbers. Trigonometric angles are in
degrees. It does not evaluate typed expressions such as `2 + 3 * 4` or work with complex numbers.

## 3. System Requirements

| Item | Requirement |
|---|---|
| Processor and memory | Any computer able to run a C compiler, 2 GB RAM |
| Operating system | Windows, Linux or macOS |
| Compiler | GCC (MinGW on Windows) |
| Editor / IDE | Code::Blocks, VS Code or any text editor |
| Version control | Git and GitHub |

## 4. Syllabus Concepts Used

| Concept | Where it is used | Syllabus module |
|---|---|---|
| Data types, operators and expressions | `calculate()` | Module 1 |
| Decision making and looping | `switch`, `while` loop, `if` validation | Module 1 |
| Arrays and strings | `names[]` array of operation names | Module 1 |
| Functions and prototypes | Separate function for each task | Module 2 |
| Structures and typedef | `Record` structure | Module 2 |
| Pointers to structures | `calculate(Record *r)` uses `r->result` | Module 2 |
| File handling | `fopen`, `fread`, `fwrite`, `fclose` | Module 2 |
| Error handling | `NULL` check after `fopen`, input checks | Module 2 |

## 5. System Design

### 5.1 Data structures

| Structure | Member | Description |
|---|---|---|
| `Record` | `int op` | Operation number |
|  | `double a, b` | Input values |
|  | `double result` | Computed answer |

### 5.2 Functions

| Function | Purpose |
|---|---|
| `main()` | Shows the menu, reads the choice and inputs |
| `showMenu()` | Prints the list of operations |
| `readNumber()` | Reads a number and rejects invalid input |
| `calculate()` | Performs the chosen operation and checks errors |
| `factorial()` | Returns the factorial of a whole number |
| `saveHistory()` | Appends a record to the file |
| `showHistory()` | Reads and prints all saved records |

### 5.3 Calculation rules

Radians = degrees × 3.14159265 / 180. Factorial is accepted for whole numbers from 0 to 170.
Logarithms need a positive input and square root needs a non-negative input.

### 5.4 Algorithm

1. Start.
2. Display the menu and read the choice.
3. If the choice is 0, print a message and go to Step 8.
4. If the choice is 13, show the history and go to Step 2.
5. If the choice is invalid, show an error and go to Step 2.
6. Read the required numbers and calculate.
7. If there is no error, display and save the result. Go to Step 2.
8. Stop.

### 5.5 Flowchart

```text
                            Start
                              |
                              v
                    Display menu, read choice
                              |
                              v
                        Choice = 0 ? ---- Yes ----> Stop
                              |
                              No
                              |
                              v
                       Choice = 13 ? ---- Yes ----> Show history
                              |                    |
                              No                   |
                              |                    |
                              v                    v
                    Choice 1 to 12 ? ---- No ----> Show error
                              |
                             Yes
                              |
                              v
                     Read numbers, calculate
                              |
                              v
             Display and save result, or show error
```

**Figure 1: Flowchart of the Function-Based Scientific Calculator**

## 6. Implementation

### 6.1 File organisation

All successful calculations are saved in the binary file `history.dat`. Each entry is one `Record`
structure written with `fwrite()` in append mode (`"ab"`). The history is read with `fread()` in `"rb"` mode.

### 6.2 Source code

GitHub repository: `https://github.com/your-team/scientific-calculator-c`

File: `calculator.c` (compile with: `gcc calculator.c -o calculator -lm`)

```c
/*
 * Function-Based Scientific Calculator
 * Concepts: functions, structures, pointers, binary file handling
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define FILE_NAME "history.dat"

typedef struct {
    int op;
    double a, b, result;
} Record;

const char *names[] = { "", "Add", "Subtract", "Multiply", "Divide",
    "Power", "Square root", "Sine", "Cosine", "Tangent",
    "Log10", "Natural log", "Factorial" };

double readNumber(const char *prompt);
double factorial(int n);
int calculate(Record *r);
void saveHistory(const Record *r);
void showHistory(void);
void showMenu(void);

double readNumber(const char *prompt)
{
    double value;
    int status, c;

    while (1) {
        printf("%s", prompt);
        status = scanf("%lf", &value);
        if (status == EOF)
            exit(0);
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        if (status == 1)
            return value;
        printf("Invalid input. Please enter a number.\n");
    }
}

double factorial(int n)
{
    double f = 1;
    int i;

    for (i = 2; i <= n; i++)
        f *= i;
    return f;
}

/* Stores the answer in r->result. Returns 0 on a math error. */
int calculate(Record *r)
{
    double rad = r->a * PI / 180.0;

    switch (r->op) {
    case 1: r->result = r->a + r->b; break;
    case 2: r->result = r->a - r->b; break;
    case 3: r->result = r->a * r->b; break;
    case 4:
        if (r->b == 0) {
            printf("Error: division by zero.\n");
            return 0;
        }
        r->result = r->a / r->b;
        break;
    case 5: r->result = pow(r->a, r->b); break;
    case 6:
        if (r->a < 0) {
            printf("Error: square root of a negative number.\n");
            return 0;
        }
        r->result = sqrt(r->a);
        break;
    case 7: r->result = sin(rad); break;
    case 8: r->result = cos(rad); break;
    case 9:
        if (fabs(cos(rad)) < 1e-12) {
             printf("Error: tan is undefined for this angle.\n");
             return 0;
        }
        r->result = tan(rad);
        break;
    case 10:
    case 11:
        if (r->a <= 0) {
             printf("Error: logarithm needs a positive number.\n");
             return 0;
        }
        r->result = r->op == 10 ? log10(r->a) : log(r->a);
        break;
    case 12:
        if (r->a < 0 || r->a > 170 || r->a != floor(r->a)) {
             printf("Error: enter a whole number from 0 to 170.\n");
             return 0;
        }
        r->result = factorial((int)r->a);
        break;
    }
    if (!isfinite(r->result)) {
        printf("Error: result is not a finite real number.\n");
        return 0;
    }
    return 1;
}

void saveHistory(const Record *r)
{
    FILE *fp = fopen(FILE_NAME, "ab");

    if (fp == NULL) {
        printf("Error: cannot open history file.\n");
        return;
    }
    fwrite(r, sizeof(Record), 1, fp);
    fclose(fp);
}

void showHistory(void)
{
    Record r;
    int count = 0;
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No history found.\n");
        return;
    }
    while (fread(&r, sizeof(Record), 1, fp) == 1) {
        printf("%d. %s (%g", ++count, names[r.op], r.a);
        if (r.op <= 5)
            printf(", %g", r.b);
        printf(") = %g\n", r.result);
    }
    fclose(fp);
}

void showMenu(void)
{
    printf("\n===== SCIENTIFIC CALCULATOR =====\n");
    printf(" 1. Add          8. Cosine\n");
    printf(" 2. Subtract     9. Tangent\n");
    printf(" 3. Multiply    10. Log base 10\n");
    printf(" 4. Divide      11. Natural log\n");
    printf(" 5. Power       12. Factorial\n");
    printf(" 6. Square root 13. Show history\n");
    printf(" 7. Sine         0. Exit\n");
}

int main(void)
{
    Record r;
    double choice;

    while (1) {
        showMenu();
        choice = readNumber("Enter your choice: ");

       if (choice == 0)
           break;
       if (choice == 13) {
           showHistory();
           continue;
       }
       if (choice < 1 || choice > 12 || choice != floor(choice)) {
           printf("Invalid choice. Try again.\n");
           continue;
       }

       r.op = (int)choice;
       r.b = 0;
       if (r.op <= 5) {
           r.a = readNumber("Enter first number: ");
           r.b = readNumber("Enter second number: ");
       } else if (r.op >= 7 && r.op <= 9) {
           r.a = readNumber("Enter angle in degrees: ");
       } else {
           r.a = readNumber("Enter number: ");
       }

       if (calculate(&r)) {
           printf("Result = %.10g\n", r.result);
           saveHistory(&r);
       }
    }
    printf("Thank you.\n");
    return 0;
}
```

## 7. Testing and Results

### 7.1 Test cases

| No. | Test | Input | Expected result | Result |
|---:|---|---|---|---|
| 1 | Addition | 1; 12, 8 | Result = 20 | Pass |
| 2 | Division by zero | 4; 10, 0 | Error: division by zero | Pass |
| 3 | Power | 5; 2, 10 | Result = 1024 | Pass |
| 4 | Square root | 6; 144 | Result = 12 | Pass |
| 5 | Negative square root | 6; -4 | Error: square root of a negative number | Pass |
| 6 | Sine | 7; 30 | Result = 0.5 | Pass |
| 7 | Undefined tangent | 9; 90 | Error: tan is undefined | Pass |
| 8 | Logarithm | 10; 1000 | Result = 3 | Pass |
| 9 | Factorial | 12; 5 | Result = 120 | Pass |
| 10 | Invalid menu choice | 20 | Invalid choice. Try again. | Pass |

### 7.2 Sample output

The screen output of one complete run is shown below. The menu is shown in full once and marked
where it appears again.

```text
===== SCIENTIFIC CALCULATOR =====
 1. Add          8. Cosine
 2. Subtract     9. Tangent
 3. Multiply    10. Log base 10
 4. Divide      11. Natural log
 5. Power       12. Factorial
 6. Square root 13. Show history
 7. Sine         0. Exit
Enter your choice: 1
Enter first number: 12
Enter second number: 8
Result = 20

[menu displayed again]
Enter your choice: 4
Enter first number: 10
Enter second number: 0
Error: division by zero.

[menu displayed again]
Enter your choice: 6
Enter number: 144
Result = 12

[menu displayed again]
Enter your choice: 7
Enter angle in degrees: 30
Result = 0.5

[menu displayed again]
Enter your choice: 12
Enter number: 5
Result = 120

[menu displayed again]
Enter your choice: 13
1. Add (12, 8) = 20
2. Square root (144) = 12
3. Sine (30) = 0.5
4. Factorial (5) = 120

[menu displayed again]
Enter your choice: 20
Invalid choice. Try again.

[menu displayed again]
Enter your choice: 0
Thank you.
```

Paste screenshots of your own program run here, one for each main operation.

## 8. Conclusion and Future Enhancements

The calculator performs the listed operations correctly for the test data, saves a history of results
and handles the tested errors with clear messages. The work gave the team practice in functions,
structures, pointers to structures and binary file handling.

Possible improvements are: evaluating complete expressions, adding inverse trigonometric
functions, clearing the history and building a graphical interface.

## 9. References

[1] Kernighan, B. W. and Ritchie, D. M., *The C Programming Language*, Prentice Hall, 2nd
Edition.

[2] Reema Thareja, *Programming in C*, Oxford University Press, Second Edition, 2016.

[3] Kanetkar, Y. P., *Let Us C*, BPB Publications.

[4] GNU Compiler Collection documentation, https://gcc.gnu.org/onlinedocs/

## Appendix A: Team Contribution

| Team member | Work done |
|---|---|
| SARAN A | Programmer |
| SARAN G | Programmer |
| SAISRIRAM S | Programmer |
