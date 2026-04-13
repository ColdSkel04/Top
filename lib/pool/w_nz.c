/*
** EPITECH PROJECT, 2025
** w_n.c
** File description:
** Wrappers for my_printf.
*/

#include <stdarg.h>
#include <unistd.h>
#include <stdio.h>
#include "../my.h"

int w_n(va_list list, int count)
{
    int *arg = va_arg(list, int *);

    my_putprinted(arg, count);
    return 0;
}

int w_z(va_list list)
{
    int nb = va_arg(list, int);

    my_revputoct(nb);
    return 0;
}
