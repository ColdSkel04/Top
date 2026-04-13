/*
** EPITECH PROJECT, 2026
** press_arrow
** File description:
** guess if the arrow is pressed
*/

#include "my.h"

void press_arrow(lines_nav_t *lines_nav)
{
    int key_pressed;

    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    key_pressed = getch();
    if (key_pressed = KEY_UP) {
        if (lines_nav->actual_lines > 0)
            lines_nav->actual_lines--;
    }
    if (key_pressed == KEY_DOWN)
        lines_nav->actual_lines++;
}


