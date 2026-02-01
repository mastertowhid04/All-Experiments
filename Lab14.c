#include <stdio.h>
int factorial(int n) {
    if (n == 0)
        return 1;
    return n * factorial(n - 1);
}
void fibonacci(int n) {
    int a = 0, b = 1, c, i;
    printf("Fibonacci Series: ");
    for (i = 1; i <= n; i++) {
        printf("%d ", a);
        c = a + b;
        a = b;
        b = c;
    }
}
int main() {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);
    fibonacci(n);
    printf("\nFactorial of %d is: %d\n", n, factorial(n));
    return 0;
}