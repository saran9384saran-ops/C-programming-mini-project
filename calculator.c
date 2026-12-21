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
