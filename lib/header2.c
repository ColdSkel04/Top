/*
** EPITECH PROJECT, 2026
** header.c
** File description:
** Next part of the header.
*/

#include "my.h"

static void get_mib_mem(line4_t *line4, FILE *mib_mem)
{
    if (!strcmp(line4->type, "MemTotal:"))
        line4->total = line4->value;
    if (!strcmp(line4->type, "MemFree:"))
        line4->free = line4->value;
    if (!strcmp(line4->type, "Buffers:"))
        line4->buff = line4->value;
    if (!strcmp(line4->type, "Cached:"))
        line4->cached = line4->value;
    if (!strcmp(line4->type, "SReclaimable:"))
        line4->claim = line4->value;
    if (!strcmp(line4->type, "Shmem:"))
        line4->shmem = line4->value;
}

void line_4(void)
{
    line4_t *line4 = malloc(sizeof(line4_t));
    FILE *mib_mem = fopen("/proc/meminfo", "r");

    while (fscanf(mib_mem, "%64s %f %*s\n", line4->type, &line4->value) == 2)
        get_mib_mem(line4, mib_mem);
    fclose(mib_mem);
    line4->used = line4->total - line4->free - line4->buff - line4->cached -
        line4->claim + line4->shmem;
    line4->buff += line4->cached + line4->claim;
    snprintf(line4->line, sizeof(line4->line), "Mib Mem : %8.1f total, %8.1f "
        "free, %8.1f used, %8.1f buff/cache\n", line4->total / 1024,
        line4->free / 1024, line4->used / 1024, line4->buff / 1024);
    mvprintw(3, 0, "%s", line4->line);
    free(line4);
}

static void get_mib_swap(line5_t *line5, FILE *mib_swap)
{
    if (!strcmp(line5->type, "SwapTotal:"))
        line5->total = line5->value;
    if (!strcmp(line5->type, "SwapFree:"))
        line5->free = line5->value;
    if (!strcmp(line5->type, "MemAvailable:"))
        line5->avail = line5->value / 1024;
}

void line_5(void)
{
    line5_t *line5 = malloc(sizeof(line5_t));
    FILE *mib_swap = fopen("/proc/meminfo", "r");

    while (fscanf(mib_swap, "%64s %f %*s\n", line5->type, &line5->value) == 2)
        get_mib_swap(line5, mib_swap);
    fclose(mib_swap);
    line5->used = (line5->total - line5->free) / 1024;
    line5->total /= 1024;
    line5->free /= 1024;
    snprintf(line5->line, sizeof(line5->line), "MiB Swap: %8.1f total, %8.1f"
        " free, %8.1f used. %8.1f avail Mem", line5->total, line5->free,
        line5->used, line5->avail);
    mvprintw(4, 0, "%s", line5->line);
    free(line5);
}

void title_header(title_t *titles)
{
    snprintf(titles->line, sizeof(titles->line), "  %*s %-*s %3s %3s %*s %*s "
        "%*s S  %%CPU  %%MEM     TIME+ COMMAND", titles->pid, "PID",
        titles->user, "USER", "PR", "NI", titles->virt, "VIRT",
        titles->res, "RES",
        titles->shr, "SHR");
    mvprintw(6, 0, "%s", titles->line);
}
