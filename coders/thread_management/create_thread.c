/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_thread.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/06 18:43:22 by mpeskov           #+#    #+#             */
/*   Updated: 2026/06/06 18:47:31 by mpeskov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	init_thread(t_data *data)
{
	int	index;

	index = 0;
	pthread_create(&data->monitoring_id, NULL, monitoring_simulation, data);
	while (index != data->nbr_coders)
	{
		pthread_create(&data->coder[index].thread_id, NULL, coder_thread,
			&data->coder[index]);
		index++;
	}
}

void	join_thread(t_data *data)
{
	int	index;

	index = 0;
	pthread_join(data->monitoring_id, NULL);
	while (index != data->nbr_coders)
	{
		pthread_join(data->coder[index].thread_id, NULL);
		index++;
	}
}
