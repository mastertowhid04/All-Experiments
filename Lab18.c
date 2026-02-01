#include <stdio.h>

int main() {
    int a, b;
    int *p1, *p2;
    p1 = &a;
    p2 = &b;
    printf("Enter two numbers: ");
    scanf("%d %d", p1, p2);
    printf("Addition: %d\n", *p1 + *p2);
    printf("Subtraction: %d\n", *p1 - *p2);
    printf("Multiplication: %d\n", (*p1) * (*p2));
    printf("Division: %d\n", *p1 / *p2);
    return 0;
}