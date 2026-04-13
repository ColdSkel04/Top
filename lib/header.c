/*
** EPITECH PROJECT, 2026
** HEADER.C
** File description:
** header file
*/

#include "my.h"

static void print_line_1(line1_t *line1)
{
    char *next1 = malloc(60);
    char *next2 = malloc(961);

    snprintf(line1->line, sizeof(line1->line), "top - %02d:%02d:%02d up ",
        line1->time->tm_hour, line1->time->tm_min, line1->time->tm_sec);
    if (line1->uptime_seconds >= 86400){
        strcat(line1->line, int_to_str(line1->days));
        strcat(line1->line, " days, ");
    }
    snprintf(next1, 60, "%2ld:%02ld, %2d user",
        line1->hours, line1->minutes, line1->nb_users);
    strcat(line1->line, next1);
    if (line1->nb_users > 1)
        strcat(line1->line, "s");
    snprintf(next2, 961, ",  load average: %.2f, %.2f, %.2f\n",
        line1->load1, line1->load5, line1->load15);
    strcat(line1->line, next2);
    mvprintw(0, 0, "%s", line1->line);
}

static void get_users(line1_t *line1)
{
    char usernames[64][32] = {0};
    int i = 0;

    line1->nb_users = 0;
    setutent();
    for (line1->users = getutent(); line1->users != NULL;
        line1->users = getutent()){
        if (line1->users->ut_type != USER_PROCESS)
            continue;
        i = 0;
        while (i < line1->nb_users &&
            strncmp(usernames[i], line1->users->ut_user, 32) != 0)
            i++;
        if (i == line1->nb_users) {
            strncpy(usernames[line1->nb_users], line1->users->ut_user, 31);
            usernames[line1->nb_users][31] = '\0';
            line1->nb_users++;
        }
    }
    endutent();
}

void line_1(void)
{
    line1_t *line1 = malloc(sizeof(line1_t));
    time_t now = time(NULL);
    FILE *uptime = fopen("/proc/uptime", "r");
    FILE *load = fopen("/proc/loadavg", "r");

    fscanf(uptime, "%lf", &line1->uptime_seconds);
    fclose(uptime);
    fscanf(load, "%lf %lf %lf", &line1->load1, &line1->load5, &line1->load15);
    fclose(load);
    line1->time = localtime(&now);
    line1->days = (long) line1->uptime_seconds / 86400;
    line1->hours = ((long) line1->uptime_seconds % 86400) / 3600;
    line1->minutes = ((long) line1->uptime_seconds % 3600) / 60;
    get_users(line1);
    print_line_1(line1);
    free(line1);
}

static void get_tasks(line2_t *line2)
{
    FILE *stat_file;
    char *path = malloc(267);
    char state;

    if (!isdigit(line2->entry->d_name[0]))
        return;
    sprintf(path, "/proc/%s/stat", line2->entry->d_name);
    stat_file = fopen(path, "r");
    fscanf(stat_file, "%*d %*s %c", &state);
    fclose(stat_file);
    line2->total++;
    if (state == 'R')
        line2->running++;
    if (state == 'S' || state == 'D' || state == 'I')
        line2->sleeping++;
    if (state == 'T')
        line2->stopped++;
    if (state == 'Z')
        line2->zombie++;
}

void line_2(void)
{
    line2_t *line2 = malloc(sizeof(line2_t));
    DIR *tot = opendir("/proc");

    line2->total = 0;
    line2->running = 0;
    line2->sleeping = 0;
    line2->stopped = 0;
    line2->zombie = 0;
    for (line2->entry = readdir(tot); line2->entry != NULL;
        line2->entry = readdir(tot))
        get_tasks(line2);
    closedir(tot);
    snprintf(line2->line, sizeof(line2->line), "Tasks: %3d total, %3d running,"
        " %3d sleeping, %3d stopped, %3d zombie\n", line2->total,
        line2->running, line2->sleeping, line2->stopped, line2->zombie);
    mvprintw(1, 0, "%s", line2->line);
    free(line2);
}

static void compute_line_3(line3_t *line3, FILE *cpu)
{
    fscanf(cpu, "cpu  %f %f %f %f %f %f %f %f",
        &line3->cur_us, &line3->cur_ni, &line3->cur_sy, &line3->cur_id,
        &line3->cur_wa, &line3->cur_hi, &line3->cur_si, &line3->cur_st);
    line3->cur_tot = line3->cur_us + line3->cur_ni + line3->cur_sy +
        line3->cur_id + line3->cur_wa + line3->cur_hi + line3->cur_si +
        line3->cur_st;
    line3->tot = line3->cur_tot - line3->prev_tot;
    line3->us = ((line3->cur_us - line3->prev_us) / line3->tot) * 100;
    line3->ni = ((line3->cur_ni - line3->prev_ni) / line3->tot) * 100;
    line3->sy = ((line3->cur_sy - line3->prev_sy) / line3->tot) * 100;
    line3->id = ((line3->cur_id - line3->prev_id) / line3->tot) * 100;
    line3->wa = ((line3->cur_wa - line3->prev_wa) / line3->tot) * 100;
    line3->hi = ((line3->cur_hi - line3->prev_hi) / line3->tot) * 100;
    line3->si = ((line3->cur_si - line3->prev_si) / line3->tot) * 100;
    line3->st = ((line3->cur_st - line3->prev_st) / line3->tot) * 100;
}

static void set_previous_cpu(line3_t *line3)
{
    line3->prev_us = line3->cur_us;
    line3->prev_ni = line3->cur_ni;
    line3->prev_sy = line3->cur_sy;
    line3->prev_id = line3->cur_id;
    line3->prev_wa = line3->cur_wa;
    line3->prev_hi = line3->cur_hi;
    line3->prev_si = line3->cur_si;
    line3->prev_st = line3->cur_st;
    line3->prev_tot = line3->cur_tot;
}

void line_3(line3_t *line3)
{
    FILE *cpu = fopen("/proc/stat", "r");

    set_previous_cpu(line3);
    compute_line_3(line3, cpu);
    fclose(cpu);
    snprintf(line3->line, sizeof(line3->line), "%%Cpu(s): %2.1f us, %2.1f sy, "
        "%2.1f ni, %2.1f id, %2.1f wa, %2.1f hi, %2.1f si, %2.1f st\n",
        line3->us, line3->sy, line3->ni, line3->id, line3->wa, line3->hi,
        line3->si, line3->st);
    mvprintw(2, 0, "%s", line3->line);
}
