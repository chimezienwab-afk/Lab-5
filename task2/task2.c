#include <stdio.h>
#include <stdlib.h>

// --- Operation Functions ---
void add(int a, int b) {
    printf("Adding 'a' and 'b'\n");
    printf("x = %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Subtracting 'b' from 'a'\n");
    printf("x = %d\n", a - b);
}

void multiply(int a, int b) {
    printf("Multiplying 'a' and 'b'\n");
    printf("x = %d\n", a * b);
}

void divide(int a, int b) {
    printf("Dividing 'a' by 'b'\n");
    printf("x = %d\n", a / b);
}

void exit_prog(int a, int b) {
    exit(0);
}

int main() {
    int a = 6;
    int b = 3;
    char input;

    // Define an array of function pointers 
    // All functions must share the same signature: void return type, taking two ints
    void (*operations[5])(int, int) = {add, subtract, multiply, divide, exit_prog};

    printf("Operand 'a' : %d | Operand 'b' : %d\n", a, b);
    printf("Specify the operation to perform (0 : add | 1 : subtract | 2 : Multiply | 3 : divide | 4 : exit): ");
    
    // Read the single character input
    scanf(" %c", &input);

    // Convert the ASCII character (e.g., '0') to an integer index (e.g., 0)
    int index = input - '0';

    // Call the corresponding function directly using the array and index
    // This entirely avoids the need for if-else or switch-case statements
    operations[index](a, b);

    return 0;
}