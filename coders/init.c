int	init_table(t_table *table, t_config config)
{
	int	i;

	table->config = config;
	table->start_time = get_current_time_ms();
	table->sim_running = 1;
	if (pthread_mutex_init(&table->print_mutex, NULL) != 0)
		return (0);
	table->dongles = malloc(sizeof(t_dongle) * config.n_coders); [cite: 123]
	table->coders = malloc(sizeof(t_coder) * config.n_coders);
	if (!table->dongles || !table->coders)
		return (0);
	i = 0;
	while (i < config.n_coders)
	{
		table->dongles[i].is_held = 0;
		table->dongles[i].available_at = 0;
		if (pthread_mutex_init(&table->dongles[i].mutex, NULL) != 0)
			return (0);
		table->coders[i].id = i + 1;
		table->coders[i].last_compile = table->start_time; [cite: 124]
		table->coders[i].compiles = 0;
		table->coders[i].table = table;
		table->coders[i].left_dongle_id = i;
		table->coders[i].right_dongle_id = (i + 1) % config.n_coders;
		i++;
	}
	return (1);
}
