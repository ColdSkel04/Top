/*
** EPITECH PROJECT, 2025
** gap.c
** File description:
** Functions for my_printf.
*/

#include <stdio.h>
#include <unistd.h>
#include "../my.h"

int flaga_loop(double nb)
{
    double decimal;
    double hexdecimal;
    int i = 0;

    decimal = (nb - (int)nb);
    nb = nb - decimal;
    while (decimal > 0 && i < 13) {
        decimal = decimal * 16;
        hexdecimal = (int)decimal;
        decimal = decimal - hexdecimal;
        if (hexdecimal < 10)
            my_putchar(hexdecimal + '0');
        if (hexdecimal >= 10)
            my_putchar(hexdecimal + 87);
        i++;
    }
    return 0;
}

int flaga_print(double nb)
{
    int count = 0;

    while (nb >= 2) {
        nb = nb / 2;
        count++;
    }
    my_putnbr(nb);
    my_putchar('.');
    flaga_loop(nb);
    my_putchar('p');
    if (count >= 0)
        my_putchar('+');
    my_putnbr(count);
    return 0;
}

int my_putfloat_hexa(double nb)
{
    if (nb == 0.0) {
        my_putstr("0x0p+0");
        return 0;
    }
    if (nb < 0) {
        my_putchar('-');
        nb = -nb;
    }
    my_putstr("0x");
    flaga_print(nb);
    return 0;
}
