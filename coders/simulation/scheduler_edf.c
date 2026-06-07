/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler_edf.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/06 19:50:06 by mpeskov           #+#    #+#             */
/*   Updated: 2026/06/07 16:02:39 by mpeskov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_priority(t_data *data, t_coder *coder);

void	scheduler_edf_add(t_data *data, t_coder *coder)
{
	t_heap	*controller;

	controller = &data->heap_control;
	pthread_mutex_lock(&controller->lock);
	heap_push(controller, coder);
	pthread_cond_broadcast(&controller->cond);
	pthread_mutex_unlock(&controller->lock);
	while (get_simulation(data) == 1)
	{
		if (is_priority(data, coder))
		{
			if (take_dongle(coder) == 0)
				break ;
		}
		usleep(500);
	}
	pthread_mutex_lock(&controller->lock);
	heap_pop(controller, coder);
	pthread_cond_broadcast(&controller->cond);
	pthread_mutex_unlock(&controller->lock);
}

static int	is_priority(t_data *data, t_coder *coder)
{
	int			left_idx;
	int			right_idx;
	long long	my_time;

	left_idx = (coder->id - 2 + data->nbr_coders) % data->nbr_coders;
	right_idx = coder->id % data->nbr_coders;
	my_time = get_burnout(coder);
	if (get_burnout(&data->coder[left_idx]) < my_time)
		return (0);
	if (get_burnout(&data->coder[right_idx]) < my_time)
		return (0);
	return (1);
}
