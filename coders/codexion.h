/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 17:46:33 by mpeskov           #+#    #+#             */
/*   Updated: 2026/04/07 17:59:08 by mpeskov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <unistd.h>
#include <stdio.h>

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

int	init_config(int argc, char **argv, t_config *config);
