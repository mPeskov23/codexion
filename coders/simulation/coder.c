/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/06 18:50:06 by mpeskov           #+#    #+#             */
/*   Updated: 2026/06/06 18:56:06 by mpeskov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*coder_thread(void *arg)
{
	t_coder	coder;

	coder = (t_coder *)arg;
	while(get_simulation(coder->data) == 1 && coder->have_finished == 0)
	{
		if (is_fifo(coder->data))
			scheduler_fifo(coder->data, coder, ADD_QUEUE);
		else
			scheduler_edf_add(coder->data, coder);
		do_action(coder, ACT_COMP);
		if (is_fifo(coder->data))
			scheduler_fifo(coder->data, coder, REMOVE_QUEUE);
		do_action(coder, ACT_DEBUG);
		do_action(coder, ACT_REFAC);
	}
	return (NULL);
}

int	take_dongle(t_coder *coder)
{
	if (try_take_dongle(coder->left_dongl
