/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 12:00:00 by ameine            #+#    #+#             */
/*   Updated: 2026/12/30 12:00:00 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_scheduler(t_simulation *sim)
{
	if (pthread_mutex_init(&sim->scheduler_mutex, 0) != 0)
		return (0);
	if (pthread_cond_init(&sim->scheduler_cond, 0) != 0)
	{
		pthread_mutex_destroy(&sim->scheduler_mutex);
		return (0);
	}
	sim->next_request_order = 0;
	return (1);
}

void	destroy_scheduler(t_simulation *sim)
{
	pthread_cond_destroy(&sim->scheduler_cond);
	pthread_mutex_destroy(&sim->scheduler_mutex);
}
