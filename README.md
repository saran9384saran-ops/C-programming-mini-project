# Function-Based Scientific Calculator in C

<p align="center">
  <img src="assets/Function-Based Scientific Calculator Infographic.png"
       alt="Function-Based Scientific Calculator in C infographic"
       width="900">
</p>

<p align="center">
  <strong>A menu-driven scientific calculator developed in C</strong><br>
  with modular functions, structures, pointers, and persistent binary-file history.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-blue" alt="Language: C">
  <img src="https://img.shields.io/badge/Compiler-GCC-orange" alt="Compiler: GCC">
  <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey" alt="Supported Platforms">
  <img src="https://img.shields.io/badge/Project-Mini%20Project-green" alt="Mini Project">
</p>

---

## Overview

The **Function-Based Scientific Calculator** is a console application developed for the course **26GE005 - Problem Solving Using C**.

It performs basic arithmetic and scientific calculations using reusable C functions. Each successful calculation is stored as a `Record` structure in a binary file, allowing the calculator to retain its history even after the program exits.

## Features

- Addition, subtraction, multiplication, and division
- Power and square root operations
- Sine, cosine, and tangent in degrees
- Base-10 and natural logarithms
- Factorial calculation
- Persistent calculation history using `history.dat`
- Input validation and clear error messages
- Modular code using functions and structures
- Pointer-based calculation handling
- Binary file reading and writing

## Supported Operations

| Option | Operation | Input |
|:------:|-----------|-------|
| 1 | Addition | Two numbers |
| 2 | Subtraction | Two numbers |
| 3 | Multiplication | Two numbers |
| 4 | Division | Two numbers |
| 5 | Power | Base and exponent |
| 6 | Square root | One number |
| 7 | Sine | Angle in degrees |
| 8 | Cosine | Angle in degrees |
| 9 | Tangent | Angle in degrees |
| 10 | Logarithm base 10 | Positive number |
| 11 | Natural logarithm | Positive number |
| 12 | Factorial | Whole number from 0 to 170 |
| 13 | Show calculation history | No input |
| 0 | Exit | - |

## Technologies Used

- **Language:** C
- **Compiler:** GCC / MinGW
- **Libraries:** Standard C Library and C Math Library
- **Concepts:** Functions, structures, pointers, arrays, control statements, and binary file handling

## Project Structure

```text
.
├── calculator.c
├── history.dat
├── assets/
│   └── Function-Based Scientific Calculator Infographic.png
└── README.md
```

`history.dat` is created automatically when the first successful calculation is saved.

## System Requirements

- A C compiler such as GCC or MinGW
- 2 GB RAM or more
- Windows, Linux, or macOS
- A terminal or code editor such as:
  - Visual Studio Code
  - Code::Blocks
  - MinGW

## Installation and Setup

### 1. Clone the Repository

```bash
git clone https://github.com/your-username/your-repository-name.git
cd your-repository-name
```

Replace the repository URL with the URL of this project.

### 2. Compile the Program

On Windows, Linux, or macOS with GCC:

```bash
gcc calculator.c -o calculator -lm
```

### 3. Run the Program

Windows:

```powershell
.\calculator.exe
```

Linux or macOS:

```bash
./calculator
```

## Sample Menu

```text
===== SCIENTIFIC CALCULATOR =====
 1. Add          8. Cosine
 2. Subtract     9. Tangent
 3. Multiply    10. Log base 10
 4. Divide      11. Natural log
 5. Power       12. Factorial
 6. Square root 13. Show history
 7. Sine         0. Exit
```

## Example Output

```text
Enter your choice: 1
Enter first number: 12
Enter second number: 8
Result = 20

Enter your choice: 7
Enter angle in degrees: 30
Result = 0.5

Enter your choice: 12
Enter number: 5
Result = 120

Enter your choice: 13
1. Add (12, 8) = 20
2. Sine (30) = 0.5
3. Factorial (5) = 120
```

## Input and Error Handling

The calculator validates:

- Invalid menu choices
- Invalid numeric input
- Division by zero
- Negative square roots
- Undefined tangent values
- Invalid logarithmic inputs
- Negative, fractional, or oversized factorial inputs
- Non-finite calculation results
- Failure to open or create `history.dat`

## How the Project Works

1. The program displays a menu and reads the user's choice.
2. The program checks whether the choice is valid.
3. Required input values are read using `readNumber()`.
4. `calculate()` performs the operation through a `switch` statement.
5. Successful results are displayed and stored in a `Record` structure.
6. `saveHistory()` appends the record to `history.dat`.
7. `showHistory()` reads all saved records and displays their operation details.

For trigonometric functions, angles entered in degrees are converted to radians using:

```text
radians = degrees × π / 180
```

## Source Code

Save the following code as `calculator.c`.

```c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define FILE_NAME "history.dat"

typedef struct {
    int op;
    double a, b, result;
} Record;

const char *names[] = {
    "", "Add", "Subtract", "Multiply", "Divide",
    "Power", "Square root", "Sine", "Cosine", "Tangent",
    "Log10", "Natural log", "Factorial"
};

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
    case 1:
        r->result = r->a + r->b;
        break;

    case 2:
        r->result = r->a - r->b;
        break;

    case 3:
        r->result = r->a * r->b;
        break;

    case 4:
        if (r->b == 0) {
            printf("Error: division by zero.\n");
            return 0;
        }
        r->result = r->a / r->b;
        break;

    case 5:
        r->result = pow(r->a, r->b);
        break;

    case 6:
        if (r->a < 0) {
            printf("Error: square root of a negative number.\n");
            return 0;
        }
        r->result = sqrt(r->a);
        break;

    case 7:
        r->result = sin(rad);
        break;

    case 8:
        r->result = cos(rad);
        break;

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

## Testing

| Test | Input | Expected Result | Status |
|------|-------|-----------------|--------|
| Addition | 12 + 8 | 20 | Pass |
| Division by zero | 10 / 0 | Clear error message | Pass |
| Power | 2 ^ 10 | 1024 | Pass |
| Square root | √144 | 12 | Pass |
| Negative square root | √-4 | Clear error message | Pass |
| Sine | sin(30°) | 0.5 | Pass |
| Undefined tangent | tan(90°) | Clear error message | Pass |
| Logarithm base 10 | log10(1000) | 3 | Pass |
| Factorial | 5! | 120 | Pass |
| Invalid menu choice | 20 | Retry prompt | Pass |

## Limitations

- Calculates one operation at a time
- Trigonometric angles must be entered in degrees
- Does not evaluate complete mathematical expressions
- Does not support complex numbers
- Uses the console-based interface

## Future Enhancements

- Expression parsing such as `2 + 3 * 4`
- Inverse trigonometric functions
- Options to clear or delete calculation history
- Improved graphical user interface
- Support for complex numbers
- Unit conversion features
- Enhanced cross-platform file management

## Team Members

| Name | Register Number | Contribution |
|------|-----------------|--------------|
| SARAN A | 7376261CS377 | Programmer |
| SARAN G | 7376261CS378 | Programmer |
| SAISRIRAM S | 7376261CS360 | Programmer |

## Academic Details

- **Institution:** Bannari Amman Institute of Technology
- **Department:** Department of [Department Name]
- **Course:** 26GE005 - Problem Solving Using C
- **Project:** Function-Based Scientific Calculator
- **Academic Year:** 2026–2027
- **Semester:** I
- **Date of Submission:** 26 December 2026

## References

1. Brian W. Kernighan and Dennis M. Ritchie, *The C Programming Language*, Prentice Hall.
2. Reema Thareja, *Programming in C*, Oxford University Press.
3. Yashavant Kanetkar, *Let Us C*, BPB Publications.
4. [GNU Compiler Collection Documentation](https://gcc.gnu.org/onlinedocs/)

## Contributing

Contributions, issues, and feature requests are welcome.

1. Fork the repository.
2. Create a feature branch.
3. Commit your changes.
4. Push the branch.
5. Open a pull request.

## License

This project was developed for academic purposes. Add a license file if you plan to distribute or reuse the project publicly.
