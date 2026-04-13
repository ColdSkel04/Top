/*
** EPITECH PROJECT, 2025
** flage_upper
** File description:
** Flag for %E
*/

#include <stdio.h>
#include <unistd.h>
#include "../my.h"

int bige_decimalprint(int fulldecimal)
{
    int full100 = 100000;
    int tt = 0;
    int finaldecimal = 0;

    for (int i = 0; i < 6; i++) {
        finaldecimal = (fulldecimal / full100) % 10;
        tt += my_putchar(finaldecimal + '0');
        full100 /= 10;
    }
    return tt;
}

int bige_print(double nb)
{
    int count = 0;
    int tt = 0;
    double decimal;
    int fulldecimal;

    while (nb >= 10) {
        nb = (nb / 10);
        count++;
    }
    decimal = nb - (int)nb;
    tt += my_putchar((int)nb + '0');
    tt += my_putchar('.');
    fulldecimal = (decimal + 1e-9) * 1000000;
    tt += bige_decimalprint(fulldecimal);
    tt += my_putchar('E');
    tt += my_putchar('+');
    if (count < 10)
        tt += my_putchar('0');
    tt += my_putnbr(count);
    return count;
}

int bige_zero(double nb)
{
    int tt = 5;

    my_putchar('0');
    my_putchar('.');
    for (int i = 0; i < 6; i++)
        tt += my_putchar('0');
    my_putchar('E');
    my_putchar('+');
    my_putchar('0');
    tt += my_putnbr(0);
    return 0;
}

int my_putscienupper(double nb)
{
    int count = 0;
    int tt = 0;
    double decimal;
    int fulldecimal;

    if (nb < 0) {
        tt += my_putchar('-');
        nb = -nb;
    }
    if (nb == 0) {
        tt += bige_zero(nb);
        return tt;
    }
    tt += bige_print(nb);
    return tt;
}

int w_e2(va_list list)
{
    float nb = va_arg(list, double);

    return my_putscienupper(nb);
}
