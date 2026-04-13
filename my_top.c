/*
** EPITECH PROJECT, 2026
** my_top.c
** File description:
** Main file for my_top.
*/

#include "lib/my.h"

static void set_titles(process_t *head, title_t *titles)
{
    for (process_t *line = head; line != NULL; line = line->next){
        if (count_digits(line->pid) > titles->pid)
            titles->pid = count_digits(line->pid);
        if (strlen(line->user) > titles->user)
            titles->user = strlen(line->user);
        if (strlen(line->virt) > titles->virt)
            titles->virt = strlen(line->virt);
        if (strlen(line->res) > titles->res)
            titles->res = strlen(line->res);
        if (strlen(line->shr) > titles->shr)
            titles->shr = strlen(line->shr);
    }
    titles->user = titles->user > 9 ? 9 : titles->user;
}

static void print(line3_t *line3, title_t *titles, process_t *head)
{
    line_1();
    line_2();
    line_3(line3);
    line_4();
    line_5();
    move(6, 0);
    attron(COLOR_PAIR(1));
    title_header(titles);
    for (int i = getcurx(stdscr); i < COLS; i++)
        addch(' ');
    attroff(COLOR_PAIR(1));
    print_processes(head, titles);
}

static int set_screen(char **av, param_t *params, title_t *titles,
    process_t **head)
{
    if (check_errors(av, params) == 84)
        return 84;
    initscr();
    start_color();
    use_default_colors();
    init_pair(1, COLOR_BLACK, COLOR_WHITE);
    noecho();
    curs_set(0);
    return 0;
}

void end_program(process_t *head, param_t *params, title_t *titles,
    line3_t *line3)
{
    free_processes(head);
    free(params);
    free(titles);
    free(line3);
    curs_set(1);
    endwin();
}

int main(int ac, char **av, char **env)
{
    param_t *params = malloc(sizeof(param_t));
    title_t *titles = malloc(sizeof(title_t));
    line3_t *line3 = malloc(sizeof(line3_t));
    process_t *head = NULL;

    if (set_screen(av, params, titles, &head) == 84)
        return 84;
    while (params->frames != 0){
        if (params->frames > 0)
            params->frames--;
        free_processes(head);
        head = NULL;
        get_processes(&head);
        set_titles(head, titles);
        print(line3, titles, head);
        refresh();
        sleep(params->delay);
    }
    end_program(head, params, titles, line3);
    return 0;
}
