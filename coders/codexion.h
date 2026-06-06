/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/05 13:44:43 by mpeskov           #+#    #+#             */
/*   Updated: 2026/06/06 18:42:41 by mpeskov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include <stdio.h>
# include <pthread.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>
# define STR_ERR_MALLOC	"Could not allocate memory\n"
# define STR_ERR_INV_ARG "Invalid argument"
# define FIFO	"fifo"
# define EDF	"edf"
# define MAX_CODERS 300

typedef struct s_dongle
{
	t_data			*data;
	long long		cooldown;
	char			id[10];
	pthread_mutex_t	lock;
}					t_dongle;

typedef struct s_coder
{
	t_data			*data;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	long long		time_burnout;
	int				id;
	int				code_compiled;
	int				finished;
	pthread_t		thread_id;
	pthread_mutex_t	mutex_burnout;
	pthread_mutex_t	mutex_finish;
}					t_coder;

typedf struct	s_heap
{
	t_coder			*tree[MAX_CODERS];
	int				size;
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
}					t_heap;

typedef struct	s_queue
{
	t_coder			*coder;
	struct s_queue	*next;
}					t_queue;

typedef struct	s_queue_manager
{
	t_queue			*first;
	t_queue			*second;
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
}					t_queue_manager;

typedef struct s_data
{
	t_coder			*coder;
	t_dongle		*dongle;
	t_heap			heap_control;
	t_queue_manager	queue_control;
	long long		burnout_max;
	long long		time_comp;
	long long		time_debug;
	long long		time_refac;
	long long		dongle_cooldown;
	long long		start_time;
	char			*scheduler;
	int				compile_required;
	int				nbr_coders;
	int				nbr_dongles;
	int				sim_active;
	pthread_t		monitoring_id;
	pthread_mutex_t	mutex_print;
	pthread_mutex_t	mutex_sim;
}					t_data;

char	*print_usage(void);
int		print_error(char *str, char *details, t_data data);
void	free_memory(t_data *data);
int		check_arg(t_data *data, char **arg);
void	init_mutex(t_data *data);
void	init_thread(t_data *data);

#endif
