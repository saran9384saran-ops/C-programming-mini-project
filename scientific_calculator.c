/* Function-Based Scientific Calculator */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

/* Reads one number, asking again if the input is invalid */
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

double add(double a, double b)      { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }
double toRadians(double deg)        { return deg * PI / 180.0; }

double factorial(int n)
{
    double result = 1;
    for (int i = 2; i <= n; i++)
        result *= i;
    return result;
}

void showMenu(void)
{
    printf("\n===== SCIENTIFIC CALCULATOR =====\n");
    printf(" 1. Addition         8. Sine\n");
    printf(" 2. Subtraction      9. Cosine\n");
    printf(" 3. Multiplication  10. Tangent\n");
    printf(" 4. Division        11. Log (base 10)\n");
    printf(" 5. Power           12. Natural log\n");
    printf(" 6. Square root     13. Exponential (e^x)\n");
    printf(" 7. Factorial       14. Modulus\n");
    printf(" 0. Exit\n");
}

/* Performs the chosen operation and prints the result */
void calculate(int choice)
{
    double a, b = 0, result;

    if ((choice >= 1 && choice <= 5) || choice == 14) {
        a = readNumber("Enter first number: ");
        b = readNumber("Enter second number: ");
    } else if (choice >= 8 && choice <= 10) {
        a = readNumber("Enter angle in degrees: ");
    } else {
        a = readNumber("Enter number: ");
    }

    switch (choice) {
    case 1: result = add(a, b); break;
    case 2: result = subtract(a, b); break;
    case 3: result = multiply(a, b); break;
    case 4:
    case 14:
        if (b == 0) {
            printf("Error: cannot divide by zero.\n");
            return;
        }
        result = (choice == 4) ? a / b : fmod(a, b);
        break;
    case 5: result = pow(a, b); break;
    case 6:
        if (a < 0) {
            printf("Error: negative number.\n");
            return;
        }
        result = sqrt(a);
        break;
    case 7:
        if (a < 0 || a > 170 || a != floor(a)) {
            printf("Error: enter a whole number from 0 to 170.\n");
            return;
        }
        result = factorial((int)a);
        break;
    case 8: result = sin(toRadians(a)); break;
    case 9: result = cos(toRadians(a)); break;
    case 10:
        if (fabs(cos(toRadians(a))) < 1e-12) {
            printf("Error: tangent is undefined for this angle.\n");
            return;
        }
        result = tan(toRadians(a));
        break;
    case 11:
    case 12:
        if (a <= 0) {
            printf("Error: number must be positive.\n");
            return;
        }
        result = (choice == 11) ? log10(a) : log(a);
        break;
    default: result = exp(a); break;
    }

    if (!isfinite(result)) {
        printf("Error: result is undefined or too large.\n");
        return;
    }
    if (fabs(result) < 1e-12)
        result = 0;
    printf("Result = %.10g\n", result);
}

int main(void)
{
    while (1) {
        showMenu();
        double input = readNumber("Enter your choice: ");

        if (input == 0)
            break;
        if (input < 1 || input > 14 || input != floor(input)) {
            printf("Invalid choice. Try again.\n");
            continue;
        }
        calculate((int)input);
    }
    printf("Thank you!\n");
    return 0;
}
