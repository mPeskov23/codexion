/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 17:49:29 by mpeskov           #+#    #+#             */
/*   Updated: 2026/06/04 15:34:45 by mpeskov          ###   ########.fr       */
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

void	print_state(t_coder *coder, char *msg)
{
	t_table	*table = coder->table;

	pthread_mutex_lock(&table->print_mutex);
	if (table->sim_running || !strcmp(msg, "burned out"))
	{
		printf("%lld %d %s\n",
			get_current_time_ms() - table->start_time,
			coder->id, msg); [cite: 144, 150]
	}
	pthread_mutex_unlock(&table->print_mutex);
}

void	*full_routine(void *arg)
{
	t_coder	*coder = (t_coder *)arg;
	t_table	*table = coder -> table;

	if (coder -> id % 2 == 0)
		usleep(1000);
	while (table -> sim_running)
	{
		acquire_dongles(coder)
		if (!table -> sim_running)
			break;
		print_state(coder, "is compiling");
		coder->last_compile = get_current_time_ms();
		smart_sleep(table->config.compile_time, table);
		release_dongles(coder);
		print_state(coder, "is debugging");
		smart_sleep(table->config.debug_time);
		print_state(coder, "is refactoring");
		smart_sleep(table->config.refactor_time);
	}
	return (NULL);
}

void	monitor_simulation(t_table *table)
{
	int	i;
	int	all_finished;

	while (table->sim_running)
	{
		all_finished = 1;
		i = 0;
		while (i < table->config.n_coders)
		{
			if (get_current_time_ms() - table->coders[i].last_compile > table->config.burnout_time)
			{
				table->sim_running = 0;
				print_state(&table->coders[i], "burned out"); [cite: 149]
				return ;
			}
			if (table->coders[i].compiles < table->config.compiles_required)
				all_finished = 0;
			i++;
		}
		if (table->config.compiles_required > 0 && all_finished)
		{
			table->sim_running = 0;
			return ;
		}
		usleep(500);
	}
}

int	run_config(t_config config)
{
	t_table	table;
	int		i;
	if (!init_table(&table, config))
		return (0);
	i = 0;
	while (i < config.n_coders)
	{
		if (pthread_create(&table.coders[i].thread, NULL, full_routine, &table.coders[i]))
			return (0);
		i++;
	}
	monitor_simulation(&table);
	i = 0;
	while (i < config.n_coders)
	{
		pthread_join(table.coders[i].thread, NULL);
		pthread_mutex_destroy(&table.dongles[i].mutex);
		i++;
	}
	pthread_mutex_destroy(&table.print_mutex);
	free(table.dongles);
	free(table.coders);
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
