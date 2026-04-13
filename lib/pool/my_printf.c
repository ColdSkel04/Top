/*
** EPITECH PROJECT, 2025
** mini printf
** File description:
** mini printf
*/

#include <stdio.h>
#include <stdarg.h>
#include <unistd.h>
#include "../my.h"

int specifier(const char *format, int count, int i, va_list list)
{
    int (*ptfct[])(va_list) = {w_di, w_di, w_u, w_c, w_s, w_o, w_x,
        w_x2, w_f, w_f, w_e, w_e2, w_a, w_a2, w_z};
    char *flags = "diucsoxXfFeEaAz";

    if (format[i] == 'n')
        w_n(list, count);
    for (int j = 0; flags[j] != '\0'; j++){
        if (format[i] == flags[j])
            count += ptfct[j](list);
    }
    return count;
}

int my_printf(const char *format, ...)
{
    va_list list;
    int count = 0;

    va_start(list, format);
    for (int i = 0; format[i] != '\0'; i++){
        if (format[i] == '%' && format[i + 1] != '%'){
            count += specifier(format, count, i + 1, list);
            i++;
            continue;
        }
        if (format[i] == '%' && format[i + 1] == '%'){
            count += my_putchar('%');
            i++;
            continue;
        }
        count += my_putchar(format[i]);
    }
    va_end(list);
    return 0;
}
