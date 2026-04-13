/*
** EPITECH PROJECT, 2026
** errors.c
** File description:
** Handle errors.
*/

#include "my.h"

int count_digits(long nb)
{
    int digits = 1;

    if (nb < 0)
        nb *= -1;
    while (nb - (int)nb != 0)
        nb *= 10;
    while (nb >= 10){
        nb /= 10;
        digits++;
    }
    return digits;
}

int is_int(char *str)
{
    for (int i = 0; str[i] != '\0'; i++){
        if (str[i] < '0' || str[i] > '9')
            return 0;
    }
    return 1;
}

int is_float(char *str)
{
    int coma = 0;

    for (int i = 0; str[i] != '\0'; i++){
        if (str[i + 1] == '\0' && str[i] == '.')
            return 0;
        if (str[i] == '.'){
            coma++;
            continue;
        }
        if (str[i] < '0' || str[i] > '9' || coma >= 2)
            return 0;
    }
    if (coma >= 2)
        return 0;
    return 1;
}

int check_errors(char **av, param_t *params)
{
    params->delay = 3;
    params->frames = -1;
    for (int i = 1; av[i] != NULL; i += 2){
        if (my_strcmp(av[i], "-U") == 0 && av[i + 1] && getpwnam(av[i + 1])){
            params->user = av[i + 1];
            continue;
        }
        if (my_strcmp(av[i], "-d") == 0 && av[i + 1] && is_float(av[i + 1])){
            params->delay = atof(av[i + 1]);
            continue;
        }
        if (my_strcmp(av[i], "-n") == 0 && av[i + 1] && is_int(av[i + 1])){
            params->frames = atof(av[i + 1]);
            continue;
        }
        return 84;
    }
    return 0;
}
