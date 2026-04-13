/*
** EPITECH PROJECT, 2026
** processes2.c
** File description:
** 2nd part of processes.c
*/

#include "my.h"

static void get_cpu_data(process_cpu_t *cpu, char *line)
{
    char *ptr = line;

    fgets(cpu->line, sizeof(cpu->line), cpu->file);
    fclose(cpu->file);
    ptr = cpu->line;
    while (*ptr != ')' && *ptr != '\0')
        ptr++;
    for (cpu->i = 3; cpu->i < 22; cpu->i++){
        while (*ptr == ' ')
            ptr++;
        if (cpu->i == 13)
            sscanf(ptr, "%lu", &cpu->utime);
        if (cpu->i == 14)
            sscanf(ptr, "%lu", &cpu->stime);
        if (cpu->i == 21)
            sscanf(ptr, "%lu", &cpu->starttime);
        while (*ptr != ' ' && *ptr != '\0')
            ptr++;
    }
}

void get_cpu(struct dirent *entry, process_t *node)
{
    process_cpu_t *cpu = malloc(sizeof(process_cpu_t));
    char path[256] = "/proc/";
    char *ptr = cpu->line;
    long hertz = sysconf(_SC_CLK_TCK);

    strcat(path, entry->d_name);
    strcat(path, "/stat");
    cpu->file = fopen(path, "r");
    get_cpu_data(cpu, ptr);
    cpu->uptime_file = fopen("/proc/uptime", "r");
    fscanf(cpu->uptime_file, "%lf", &cpu->uptime);
    fclose(cpu->uptime_file);
    cpu->seconds = cpu->uptime - (cpu->starttime / (double)hertz);
    if (cpu->seconds > 0)
        node->cpu = ((cpu->utime + cpu->stime) / (double)hertz) /
            cpu->seconds * 100.0;
    else
        node->cpu = 0.0;
    get_time(entry, node, cpu->utime, cpu->stime);
    free(cpu);
}

void get_mem(process_t *node, unsigned long res)
{
    FILE *meminfo = fopen("/proc/meminfo", "r");
    unsigned long total_mem = 0;
    long page_size = sysconf(_SC_PAGE_SIZE);

    fscanf(meminfo, "MemTotal: %lu kB", &total_mem);
    fclose(meminfo);
    node->mem = ((res * page_size) / 1024.0) / total_mem * 100.0;
    if (total_mem > 0)
        node->mem = ((res * page_size) / 1024.0) / total_mem * 100.0;
    else
        node->mem = 0.0;
}

void get_time(struct dirent *entry, process_t *node,
    unsigned long utime, unsigned long stime)
{
    long hertz = sysconf(_SC_CLK_TCK);
    double total_time = (utime + stime) / (double)hertz;
    int minutes = (int)(total_time / 60);
    double seconds = total_time - (minutes * 60);

    snprintf(node->time, 16, "%d:%05.2f", minutes, seconds);
}

void get_command(struct dirent *entry, process_t *node)
{
    char path[256] = "/proc/";
    FILE *file;

    strcat(path, entry->d_name);
    strcat(path, "/comm");
    file = fopen(path, "r");
    if (!file) {
        strcpy(node->command, "?");
        return;
    }
    fgets(node->command, sizeof(node->command), file);
    node->command[strcspn(node->command, "\n")] = '\0';
    fclose(file);
}
