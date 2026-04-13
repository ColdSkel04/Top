/*
** EPITECH PROJECT, 2025
** A.c
** File description:
** Functions for my_printf.
*/

#include <stdio.h>
#include <unistd.h>
#include "../my.h"

int flaga_loop_big(double nb)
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
            my_putchar(hexdecimal + 55);
        i++;
    }
    return 0;
}

int flaga_print_big(double nb)
{
    int count = 0;

    while (nb >= 2) {
        nb = nb / 2;
        count++;
    }
    my_putnbr(nb);
    my_putchar('.');
    flaga_loop_big(nb);
    my_putchar('P');
    if (count >= 0)
        my_putchar('+');
    my_putnbr(count);
    return 0;
}

int my_putfloat_hexaupper(double nb)
{
    if (nb == 0.0) {
        my_putstr("0P0P+0");
        return 0;
    }
    if (nb < 0) {
        my_putchar('-');
        nb = -nb;
    }
    my_putstr("0X");
    flaga_print_big(nb);
    return 0;
}
