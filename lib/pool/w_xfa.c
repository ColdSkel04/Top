/*
** EPITECH PROJECT, 2025
** wf_s.c
** File description:
** Wrappers for my_printf.
*/

#include <stdarg.h>
#include <unistd.h>
#include <stdio.h>
#include "../my.h"

int w_x(va_list list)
{
    int nb = va_arg(list, int);

    return my_puthexa(nb);
}

int w_x2(va_list list)
{
    int nb = va_arg(list, int);

    return my_bigx(nb);
}

int w_f(va_list list)
{
    float nb = va_arg(list, double);

    return my_putfloat(nb);
}

int w_a(va_list list)
{
    float nb = va_arg(list, double);

    return my_putfloat_hexa(nb);
}

int w_a2(va_list list)
{
    float nb = va_arg(list, double);

    return my_putfloat_hexaupper(nb);
}
