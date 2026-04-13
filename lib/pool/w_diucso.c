/*
** EPITECH PROJECT, 2025
** wf_diuo.c
** File description:
** Wrappers for my_printf.
*/

#include <stdarg.h>
#include <unistd.h>
#include <stdio.h>
#include "../my.h"

int w_di(va_list list)
{
    int nb = va_arg(list, int);

    return my_putnbr(nb);
}

int w_u(va_list list)
{
    int nb = va_arg(list, int);

    return my_putunsnbr(nb);
}

int w_c(va_list list)
{
    char c = va_arg(list, int);

    return my_putchar(c);
}

int w_s(va_list list)
{
    char *s = va_arg(list, char *);

    return my_putstr(s);
}

int w_o(va_list list)
{
    int nb = va_arg(list, int);

    return my_putoct(nb);
}
