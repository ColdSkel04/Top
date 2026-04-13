/*
** EPITECH PROJECT, 2025
** f1.c
** File description:
** Functions for my_printf.
*/

#include <stdio.h>
#include <unistd.h>
#include "../my.h"

int my_putnbr(int nb)
{
    int count = 0;

    if (nb < 0){
        nb = nb * -1;
        count += my_putchar('-');
    }
    if (nb >= 10)
        count += my_putnbr(nb / 10);
    count += my_putchar(nb % 10 + 48);
    return count;
}

int my_putunsnbr(unsigned int nb)
{
    int count = 0;

    if (nb >= 10)
        count += my_putunsnbr(nb / 10);
    count += my_putchar(nb % 10 + 48);
    return count;
}

int my_putchar(char c)
{
    write(1, &c, 1);
    return 1;
}

int my_putstr(char const *str)
{
    int count = 0;

    while (*str != '\0') {
        count += my_putchar(*str);
        str++;
    }
    return count;
}

int my_putoct(int nb)
{
    int count = 0;

    if (nb < 0){
        nb = nb * -1;
        count += my_putchar('-');
    }
    if (nb >= 8)
        my_putoct(nb / 8);
    count += my_putchar(nb % 8 + 48);
    return (count);
}
