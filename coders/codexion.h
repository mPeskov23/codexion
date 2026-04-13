/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 17:46:33 by mpeskov           #+#    #+#             */
/*   Updated: 2026/04/13 12:16:05 by mpeskov          ###   ########.fr       */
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

int		init_config(int argc, char **argv, t_config *config);
int		run_config(t_config config);
void	*full_routine(void *conf);
long	get_time_in_ms(struct timeval tv);
#endif
