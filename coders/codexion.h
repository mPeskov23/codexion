/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpeskov <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/05 13:44:43 by mpeskov           #+#    #+#             */
/*   Updated: 2026/06/05 13:56:29 by mpeskov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include <stdio.h>
# include <pthread.h>
# define MAX_CODERS 300
#endif

typedef struct s_dongle
{
	t_data			*data;
	long long		cooldown;
	char			id[10];
	pthread_mutex_t	lock;
}					t_dongle;

typedef struct s_coder
{
	t_data			*data;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	long long		time_burnout;
	int				id;
	int				code_compiled;
	int				finished;
	pthread_t		thread_id;
	pthread_mutex_t	mutex_burnout;
	pthread_mutex_t	mutex_finish;
}					t_coder;

typedf struct	s_heap
{
	t_coder			*tree[MAX_CODERS];
	int				size;
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
}					t_heap;

typedef struct s_data
{
	t_coder		*coder;
	t_dongle	*dongle;
	t_heap		heap_control;
}
