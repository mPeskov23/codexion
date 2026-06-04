#include "codexion.h"

long long	get_current_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000LL) + (tv.tv_usec / 1000LL));
}

void	smart_sleep(long long time_in_ms, t_table *table)
{
	long long	start;

	start = get_current_time_ms();
	while (table->sim_running)
	{
		if (get_current_time_ms() - start >= time_in_ms)
			break ;
		usleep(500);
	}
}
