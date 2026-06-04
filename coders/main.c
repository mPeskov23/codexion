/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 17:49:29 by mpeskov           #+#    #+#             */
/*   Updated: 2026/06/04 15:20:08 by mpeskov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_config(int argc, char **argv, t_config *config)
{
	int		num[7];
	int		i;

	i = 1;
	while (i < argc)
	{
		if (atoi(argv[i]) > 0)
			num[i - 1] = atoi(argv[i]);
		else
			return (0);
		i++;
	}
	config -> n_coders = num[0];
	config -> burnout_time = num[1];
	config -> compile_time = num[2];
	config -> debug_time = num[3];
	config -> refactor_time = num[4];
	config -> compiles_required = num[5];
	config -> dongle_cooldown = num[6];
	if (!strcmp(argv[8], "fifo") || !strcmp(argv[8], "edf"))
		config -> scheduler = argv[8];
	else
		return (0);
	return (1);
}

void	*full_routine(void *arg)
{
	t_coder	*coder = (t_coder *)arg;

	while (coder -> table.sim_running)
	{
		acquire_dongles(coder);
		print_state(coder, "is compiling");
		coder->last_compile_start = get_current_time_ms();
		smart_sleep(coder->table->config.compile_time);
		release_dongles(coder);
		print_state(coder, "is debugging");
		smart_sleep(coder->table->config.debug_time);
		print_state(coder, "is refactoring");
		smart_sleep(coder->table->config.refactor_time);
	}
	return (NULL);
}

int	run_config(t_config config)
{
	int			i;
	pthread_t	*th;

	th = (pthread_t *)malloc(sizeof(pthread_t) * config.n_coders);
	i = 0;
	while (i < config.n_coders)
	{
		if (pthread_create(&th[i], NULL, full_routine, (void *)&config))
			return (0);
		i++;
	}
	i = 0;
	while (i < config.n_coders)
	{
		if (pthread_join(th[i], NULL))
			return (0);
		i++;
	}
	free(th);
	return (1);
}

int	main(int argc, char **argv)
{
	t_config	config;

	if (argc != 9)
	{
		fprintf(stderr, "Incorrect number of arguments\n");
		return (1);
	}
	else
	{
		if (!init_config(argc, argv, &config))
		{
			fprintf(stderr, "Incorrect type of arguments\n");
			return (1);
		}
		if (!run_config(config))
		{
			fprintf(stderr, "Error in simulation\n");
			return (1);
		}
	}
	return (0);
}
