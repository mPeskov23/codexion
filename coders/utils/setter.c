/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/06 20:44:11 by mpeskov           #+#    #+#             */
/*   Updated: 2026/06/06 20:46:21 by mpeskov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	set_burnout(t_coder *coder)
{
	pthread_mutex_lock(&coder->mutex_burnout);
	coder->time_burnout = get_time_ms();
	pthread_mutex_unlock(&coder->mutex_burnout);
}

void	set_finished(t_coder *coder)
{
	pthread_mutex_lock(&coder->mutex_finish);
	coder->have_finished = 1;
	pthread_mutex_unlock(&coder->mutex_finish);
}
