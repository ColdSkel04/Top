/*
** EPITECH PROJECT, 2025
** name
** File description:
** Functions for my_printf.
*/

#include <unistd.h>
#include "../my.h"

int my_puthexa(unsigned int nb)
{
    int i = 0;
    int count = 0;

    if (nb >= 16)
        count += my_puthexa(nb / 16);
    i = nb % 16;
    if (i < 10)
        count += my_putchar(i + '0');
    else if (i >= 10)
        count += my_putchar(i + 87);
    return count;
}

int my_bigx(unsigned int nb)
{
    int i;

    if (nb >= 16)
        my_bigx(nb / 16);
    i = nb % 16;
    if (i < 10)
        my_putchar(i + '0');
    else if (i >= 10)
        my_putchar(i + 55);
    return 0;
}

int my_putfloat(float nb)
{
    int dec = nb;
    int count = 7;

    my_putnbr(dec);
    my_putchar('.');
    nb -= dec;
    while (nb - dec != 0 && nb < 100000){
        nb *= 10;
        dec = nb;
        count++;
    }
    while (dec % 10 >= 5)
        dec += 1;
    my_putnbr(dec);
    return count;
}

int my_putprinted(int *arg, int count)
{
    *arg = count;
    return 0;
}

int my_revputoct(int nb)
{
    int rest = 0;
    int power = 1;
    int oct = 0;

    while (nb > 0){
        rest = nb % 10;
        oct += rest * power;
        power *= 8;
        nb /= 10;
    }
    my_putnbr(oct);
    return 0;
}
