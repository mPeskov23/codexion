/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 17:46:33 by mpeskov           #+#    #+#             */
/*   Updated: 2026/06/04 17:29:04 by mpeskov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include <pthread.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>

typedef struct s_config
{
	int		n_coders;
	int		burnout_time;
	int		compile_time;
	int		debug_time;
	int		refactor_time;
	int		compiles_required;
	int		dongle_cooldown;
	char	*scheduler;
}			t_config;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	int				is_held;
	long long		available_in;
}			t_dongle;

typedef struct	s_coder
{
	int	id;
	pthread_t		thread;
	long long		last_compile;
	int				compiles;
	int				left_dongle_id;
	int				right_dongle_id;
	struct s_table	*table;
}				t_coder;

typedef struct	s_table
{
	t_config		config;
	t_dongle		*dongles;
	t_coder			*coders;
	pthread_mutex_t	print_mutex;
	long long		start_time;
	int				sim_running;
}				t_table;

int			init_config(int argc, char **argv, t_config *config);
int			run_config(t_config config);
void		*full_routine(void *conf);
long long	get_current_time_ms(void);
void		acquire_dongles(struct s_coder *coder);
void	smart_sleep(long long time_in_ms, t_table *table);
#endif
