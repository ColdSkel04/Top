/*
** EPITECH PROJECT, 2025
** collide.c
** File description:
** File to handle collisions.
*/

#include "../my.h"

char *int_to_str(int nb)
{
    char *str = malloc(sizeof(16));
    char c;
    int i = 0;

    if (nb == 0)
        return ("0");
    while (nb > 0){
        str[i] = (nb % 10) + '0';
        i++;
        nb = nb / 10;
    }
    str[i] = '\0';
    i--;
    for (int j = 0; j < i; j++){
        c = str[j];
        str[j] = str[i];
        str[i] = c;
        i--;
    }
    return (str);
}

float my_sqrt(float nb)
{
    float guess = 0;
    float prev = 0;

    if (nb < 0)
        return -1.0;
    if (nb == 0)
        return 0.0;
    guess = nb / 2.0;
    for (int i = 0; i < 50; i++){
        prev = guess;
        guess = 0.5 * (guess + nb / guess);
        if (prev == guess)
            break;
    }
    return guess;
}
