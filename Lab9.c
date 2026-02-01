#include <stdio.h>
int main()
{
    int decimal;
    char hex[20];
    printf("Enter a decimal number: ");
    scanf("%d", &decimal);
    sprintf(hex, "%X", decimal);
    printf("Hexadecimal equivalent: %s", hex);
    return 0;
}