/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destroy.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/06 20:14:15 by mpeskov           #+#    #+#             */
/*   Updated: 2026/06/07 14:38:58 by mpeskov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	destroy_mutex_cond(t_data *data);

void	destroy_mutex(t_data *data)
{
	int	index;

	index = 0;
	while (index != data->nbr_coders)
	{
		pthread_mutex_destroy(&data->dongle[index].lock);
		pthread_mutex_destroy(&data->coder[index].mutex_burnout);
		pthread_mutex_destroy(&data->coder[index].mutex_finish);
		index++;
	}
	pthread_mutex_destroy(&data->mutex_print);
	pthread_mutex_destroy(&data->mutex_sim);
	pthread_mutex_destroy(&data->queue_control.lock);
	pthread_mutex_destroy(&data->heap_control.lock);
	destroy_mutex_cond(data);
}

static void	destroy_mutex_cond(t_data *data)
{
	pthread_cond_destroy(&data->queue_control.cond);
	pthread_cond_destroy(&data->heap_control.cond);
}
