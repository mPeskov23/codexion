/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logs.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/06 19:30:14 by mpeskov           #+#    #+#             */
/*   Updated: 2026/06/06 19:35:56 by mpeskov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	print_logs(int index, char *dongle_id, char *action, t_data *data)
{
	long long	time;

	pthread_mutex_lock(&data->mutex_print);
	time = get_time_ms() - data->start_time;
	if (strcmp(action, ACT_TAKE) == 0)
		printf(LOG_TAKE_DONGLE, time, index, dongle_id);
	else if (strcmp(action, ACT_COMP) == 0)
		printf(LOG_COMPILING, time, index,
			data->coder[index - 1].code_compiled + 1);
	else if (strcmp(action, ACT_DEBUG) == 0)
		printf(LOG_DEBUGGING, time, index);
	else if (strcmp(action, ACT_REFAC) == 0)
		printf(LOG_REFACTOR, time, index);
	else if (strcmp(action, ACT_BURNS) == 0)
		printf(LOG_BURNS_OUT, time, index);
	pthread_mutex_unlock(&data->mutex_print);
}
