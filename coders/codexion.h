#include <pthread.h>
#include <unistd.h>
#include <stdio.h>

typedef struct s_config
{
    int     n_coders;
    int     burnout_time;
    int     compile_time;
    int     debug_time;
    int     refactor_time;
    int     compiles_required;
    int     dongle_cooldown;
    char    *scheduler;
}           t_config;

int init_config(int argc, char **argv, t_config *config);
