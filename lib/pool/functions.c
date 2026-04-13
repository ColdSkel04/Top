/*
** EPITECH PROJECT, 2025
** functions.c
** File description:
** Functions for my_ls.
*/

#include "../my.h"

int my_strcmp(char *s1, char *s2)
{
    int i = 0;

    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i])
            return (s1[i] - s2[i]);
        i++;
    }
    return (s1[i] - s2[i]);
}

char *merge_path(const char *s1, char *s2)
{
    int j = 0;
    int len = my_conststrlen(s1) + my_conststrlen(s2);
    int n = (my_conststrlen(s1) > 0 && s1[my_conststrlen(s1) - 1] != '/');
    char *result = malloc(len + n + 1);

    for (int i = 0; i < my_conststrlen(s1); i++) {
        result[j] = s1[i];
        j++;
    }
    if (n){
        result[j] = '/';
        j++;
    }
    for (int i = 0; i < my_conststrlen(s2); i++) {
        result[j] = s2[i];
        j++;
    }
    result[j] = '\0';
    return result;
}

int my_strlen(char *string)
{
    int i = 0;

    while (string[i] != '\0')
        i++;
    return i;
}

int my_conststrlen(const char *string)
{
    int i = 0;

    while (string[i] != '\0')
        i++;
    return i;
}
