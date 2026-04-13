/*
** EPITECH PROJECT, 2026
** processes.c
** File description:
** Functions to get processes.
*/

#include "my.h"

static void get_username(struct dirent *entry, process_t *node)
{
    int uid = 0;
    int i;
    FILE *file;
    char path[256] = "/proc/";
    struct passwd *pw;

    strcat(path, entry->d_name);
    strcat(path, "/status");
    file = fopen(path, "r");
    fscanf(file, "Uid: %d\n", &uid);
    pw = getpwuid(uid);
    for (i = 0; pw->pw_name[i] != '\0' && i < 8; i++){
        node->user[i] = pw->pw_name[i];
        if (i == 7){
            node->user[i] = '+';
            node->user[i + 1] = '\0';
            return;
        }
    }
    node->user[i] = '\0';
}

static void parse_stat(process_t *node, char *line)
{
    char data[1024];
    int i = 2;

    while (line[i - 2] != ')')
        i++;
    for (int j = 0; line[i] != '\0'; j++){
        data[j] = line[i];
        i++;
    }
    sscanf(data, "%c %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %f"
        " %f %*d %*d %s %s", &node->s, &node->cpu, &node->mem,
        node->pr, node->ni);
    if (atoi(node->pr) >= 100 || atoi(node->pr) <= -100)
        strcpy(node->pr, "rt");
    if (atoi(node->ni) >= 100 || atoi(node->ni) <= -100)
        strcpy(node->ni, "rt");
}

static void get_prni(struct dirent *entry, process_t *node)
{
    char path[256] = "/proc/";
    char line[1024];
    FILE *file;

    strcat(path, entry->d_name);
    strcat(path, "/stat");
    file = fopen(path, "r");
    fgets(line, sizeof(line), file);
    fclose(file);
    parse_stat(node, line);
}

static void get_unit(process_t *node, int virt, int res, int shr)
{
    long s = sysconf(_SC_PAGE_SIZE);

    snprintf(node->virt, 8, "%lu", virt * s / 1024);
    snprintf(node->res, 8, "%lu", res * s / 1024);
    snprintf(node->shr, 8, "%lu", shr * s / 1024);
    if (virt * s / 1024 > 9999999)
        snprintf(node->virt, 8, "%.1fg", (virt * s / 1024.0) / (1024 * 1024));
    if (res * s / 1024 > 9999999)
        snprintf(node->res, 8, "%.1fg", (res * s / 1024.0) / (1024 * 1024));
    if (shr * s / 1024 > 9999999)
        snprintf(node->shr, 8, "%.1fg", (shr * s / 1024.0) / (1024 * 1024));
}

static void get_statm(struct dirent *entry, process_t *node)
{
    char path[256] = "/proc/";
    unsigned long virt = 0;
    unsigned long res = 0;
    unsigned long shr = 0;
    FILE *file;

    strcat(path, entry->d_name);
    strcat(path, "/statm");
    file = fopen(path, "r");
    if (!file)
        return;
    fscanf(file, "%lu %lu %lu", &virt, &res, &shr);
    fclose(file);
    get_unit(node, virt, res, shr);
    get_mem(node, res);
}

int is_digit(char *str)
{
    if (str[0] == '\0')
        return 0;
    for (int i = 0; str[i] != '\0'; i++){
        if (str[i] < '0' || str[i] > '9')
            return 0;
    }
    return 1;
}

void get_processes(process_t **head)
{
    struct dirent *entry;
    DIR *pid = opendir("/proc");
    process_t *node = NULL;

    for (entry = readdir(pid); entry != NULL; entry = readdir(pid)){
        if (is_digit(entry->d_name)){
            node = malloc(sizeof(process_t));
            node->pid = atoi(entry->d_name);
            get_username(entry, node);
            get_prni(entry, node);
            get_statm(entry, node);
            get_cpu(entry, node);
            get_command(entry, node);
            node->next = *head;
            *head = node;
        }
    }
    closedir(pid);
}

process_t *reverse_list(process_t *head)
{
    process_t *prev = NULL;
    process_t *next = NULL;

    for (process_t *current = head; current != NULL; current = next){
        next = current->next;
        current->next = prev;
        prev = current;
    }
    return prev;
}

void print_processes(process_t *head_r, title_t *titles)
{
    int i = 7;
    process_t *head = reverse_list(head_r);

    for (process_t *head_cpy = head; i <= LINES && head_cpy != NULL;
        head_cpy = head_cpy->next){
        snprintf(head_cpy->line, sizeof(head_cpy->line),
            "%*d %-*s %3s %3s %*s %*s %*s %c %5.1f %5.1f %9s %s", titles->pid,
            head_cpy->pid, titles->user, head_cpy->user, head_cpy->pr,
            head_cpy->ni, titles->virt, head_cpy->virt, titles->res,
            head_cpy->res, titles->shr, head_cpy->shr, head_cpy->s,
            head_cpy->cpu, head_cpy->mem, head_cpy->time, head_cpy->command);
        mvprintw(i, 0, "  %s", head_cpy->line);
        i++;
    }
}

void free_processes(process_t *head)
{
    process_t *tmp;

    while (head != NULL) {
        tmp = head;
        head = head->next;
        free(tmp);
    }
}
