/*
** EPITECH PROJECT, 2025
** flage
** File description:
** flag for %e
*/

#include <stdio.h>
#include <unistd.h>
#include "../my.h"

int flage_decimalprint(int fulldecimal)
{
    int tt = 0;
    int full100 = 100000;
    int finaldecimal = 0;

    for (int i = 0; i < 6; i++) {
        finaldecimal = (fulldecimal / full100) % 10;
        tt += my_putchar((finaldecimal) + '0');
        full100 /= 10;
    }
    return tt;
}

int flage_print(double nb)
{
    int tt = 0;
    int count = 0;
    double decimal = 0;
    int fulldecimal = 0;

    while (nb >= 10) {
        nb = (nb / 10);
        count++;
    }
    decimal = nb - (int)nb;
    tt += my_putchar((int)nb + '0');
    tt += my_putchar('.');
    fulldecimal = (decimal + 1e-9) * 1000000;
    tt += flage_decimalprint(fulldecimal);
    tt += my_putchar('e');
    tt += my_putchar('+');
    if (count < 10)
        tt += my_putchar('0');
    tt += my_putnbr(count);
    return tt;
}

int flage_zero(double nb)
{
    int tt = 0;

    tt += my_putchar('0');
    tt += my_putchar('.');
    for (int i = 0; i < 6; i++)
        tt += my_putchar('0');
    tt += my_putchar('e');
    tt += my_putchar('+');
    tt += my_putchar('0');
    tt += my_putnbr(0);
    return tt;
}

int my_putscien(double nb)
{
    int tt = 0;
    int count = 0;
    double decimal;
    int fulldecimal;

    if (nb < 0) {
        tt += my_putchar('-');
        nb = -nb;
    }
    if (nb == 0) {
        tt += flage_zero(nb);
        return tt;
    }
    tt += flage_print(nb);
    return tt;
}

int w_e(va_list list)
{
    float nb = va_arg(list, double);

    return my_putscien(nb);
}
