/*
** EPITECH PROJECT, 2025
** my.h
** File description:
** Include the functions of libmy.a.
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>
#include <criterion/criterion.h>
#include <ctype.h>
#include <dirent.h>
#include <fcntl.h>
#include <grp.h>
#include <langinfo.h>
#include <locale.h>
#include <math.h>
#include <ncurses.h>
#include <pwd.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/sysinfo.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include <utmp.h>

#ifndef MI_H
    #define MI_H

typedef struct lines_nav {
    int max_lines;
    int actual_lines;
    int display_scroll;
} lines_nav_t;

typedef struct param {
    char *user;
    float delay;
    int frames;
} param_t;

typedef struct line1 {
    char line[100];
    struct tm *time;
    double uptime_seconds;
    long days;
    long hours;
    long minutes;
    struct utmp *users;
    int nb_users;
    double load1;
    double load5;
    double load15;
} line1_t;

typedef struct line2 {
    char line[100];
    struct dirent *entry;
    int total;
    int running;
    int sleeping;
    int stopped;
    int zombie;
} line2_t;

typedef struct line3 {
    char line[100];
    float us;
    float sy;
    float ni;
    float id;
    float wa;
    float hi;
    float si;
    float st;
    float tot;
    float prev_us;
    float prev_sy;
    float prev_ni;
    float prev_id;
    float prev_wa;
    float prev_hi;
    float prev_si;
    float prev_st;
    float prev_tot;
    float cur_us;
    float cur_sy;
    float cur_ni;
    float cur_id;
    float cur_wa;
    float cur_hi;
    float cur_si;
    float cur_st;
    float cur_tot;
} line3_t;

typedef struct line4 {
    char line[100];
    float total;
    float free;
    float used;
    float buff;
    float cached;
    float claim;
    float shmem;
    float value;
    char type[14];
} line4_t;

typedef struct line5 {
    char line[100];
    float total;
    float free;
    float used;
    float avail;
    float value;
    char type[14];
} line5_t;

typedef struct title {
    char line[100];
    int pid;
    int user;
    int virt;
    int res;
    int shr;
} title_t;

typedef struct process {
    char line[1024];
    int pid;
    char user[9];
    char pr[9];
    char ni[9];
    char virt[8];
    char res[8];
    char shr[8];
    char s;
    float cpu;
    float mem;
    char time[15];
    char command[40];
    struct process *next;
} process_t;

typedef struct process_cpu {
    char line[1024];
    FILE *file;
    FILE *uptime_file;
    unsigned long utime;
    unsigned long stime;
    unsigned long starttime;
    double uptime;
    double seconds;
    int i;
} process_cpu_t;

int my_putchar(char c);
int my_putnbr(int nb);
int my_putunsnbr(unsigned int nb);
int my_putoct(int nb);
int my_revputoct(int nb);
int my_putstr(const char *str);
int my_putfloat(float nb);
int my_putprinted(int *arg, int count);
int my_putscien(double nb);
int my_puthexa(unsigned int nb);
int my_bigx(unsigned int nb);
int my_putfloat_hexaupper(double nb);
int my_putfloat_hexa(double nb);
int flage_zero(double nb);
int flage_print(double nb);
int flage_decimalprint(int fulldecimal);
int bige_decimalprint(int fulldecimal);
int bige_print(double nb);
int bige_zero(double nb);
int my_bige(double nb);
int flaga(double nb);
int flaga_print(double nb);
int flaga_loop(double nb);
int flaga_big(double nb);
int flaga_print_big(double nb);
int flaga_loop_big(double nb);
int w_di(va_list);
int w_u(va_list);
int w_c(va_list);
int w_s(va_list);
int w_o(va_list);
int w_x(va_list);
int w_x2(va_list);
int w_f(va_list);
int w_e(va_list);
int w_e2(va_list);
int w_a(va_list);
int w_a2(va_list);
int w_p(va_list);
int w_z(va_list);
int w_n(va_list list, int count);
int specifier(const char *format, int count, int i, va_list list);
int my_printf(const char *, ...);
int multi_strcmp2(char *string, char *next);
int multi_strcmp(char *string, ...);
int my_strcmp(char *s1, char *s2);
int my_strlen(char *string);
int my_conststrlen(const char *string);
char *merge_path(const char *str1, char *str2);
int str_to_int(char *str);
int my_filelen(const char *filename);
float my_sqrt(float nb);
char *int_to_str(int nb);
int is_int(char *str);
int is_float(char *str);
int count_digits(long nb);
int is_digit(char *str);
int check_errors(char **av, param_t *params);
void line_1(void);
void line_2(void);
void line_3(line3_t *line3);
void line_4(void);
void line_5(void);
void title_header(title_t *titles);
void get_processes(process_t **head);
void get_cpu(struct dirent *entry, process_t *node);
void get_mem(process_t *node, unsigned long res);
void get_time(struct dirent *entry, process_t *node,
    unsigned long utime, unsigned long stime);
void get_command(struct dirent *entry, process_t *node);
void print_processes(process_t *head_r, title_t *titles);
void free_processes(process_t *head);

#endif
