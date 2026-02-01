#include <stdio.h>
int main() {
    FILE *fp;
    char str[100];
    fp = fopen("test.txt", "w");
    fprintf(fp, "Welcome to C File Handling\n");
    fputs("This is CSE 1211 Lab\n", fp);
    fclose(fp);
    fp = fopen("test.txt", "r");
    printf("File Content:\n");
    while (fgets(str, 100, fp) != NULL) {
        printf("%s", str);
    }
    fseek(fp, 0, SEEK_END);
    printf("\nFile size: %ld bytes\n", ftell(fp));
    rewind(fp);
    fclose(fp);
    return 0;
}