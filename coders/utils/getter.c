/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   getter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/06 20:39:11 by mpeskov           #+#    #+#             */
/*   Updated: 2026/06/06 20:43:24 by mpeskov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	get_simulation(t_data *data)
{
	int	status;

	status = 0;
	pthread_mutex_lock(&data->mutex_simu);
	status = data->simulation_active;
	pthread_mutex_unlock(&data->mutex_simu);
	return (status);
}

long long	get_burnout(t_coder *coder)
{
	long long	burnout;

	burnout = 0;
	pthread_mutex_lock(&coder->mutex_burnout);
	burnout = coder->time_burnout;
	pthread_mutex_unlock(&coder->mutex_burnout);
	return (burnout);
}

int	get_have_finished(t_coder *coder)
{
	int finished;

	finished = 0;
	pthread_mutex_lock(&coder->mutex_finish);
	finished = coder->have_finished;
	pthread_mutex_unlock(&coder->mutex_finish);
	return (finished);
}
