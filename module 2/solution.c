#include <stdio.h>

void to_base_n(unsigned long n, int base);

int main(void)
{
    unsigned long number;
    int base;

    printf("Enter an integer and target base (2-16), or q to quit:\n");
    while (scanf("%lu %d", &number, &base) == 2)
    {
        if (base < 2 || base > 16)
        {
            printf("Error: Base must be between 2 and 16.\n");
        }
        else
        {
            printf("Base %d equivalent: ", base);
            if (base == 8)
                putchar('0');
            else if (base == 16)
                printf("0x");

            to_base_n(number, base);
            putchar('\n');
        }
        printf("Enter an integer and target base (2-16), or q to quit:\n");
    }
    printf("Done.\n");

    return 0;
}

void to_base_n(unsigned long n, int base)
{
    const char digits[] = "0123456789!@#$%^";
    int r;

    r = n % base;
    if (n >= (unsigned long)base)
        to_base_n(n / base, base);

    putchar(digits[r]);
}
