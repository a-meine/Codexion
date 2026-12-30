/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 12:00:00 by ameine            #+#    #+#             */
/*   Updated: 2026/12/30 12:00:00 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>

int	init_dongles(t_simulation *sim)
{
	int	i;

	sim->initialized_dongles = 0;
	sim->dongles = malloc(sizeof(t_dongle) * sim->config.number_of_coders);
	if (!sim->dongles)
		return (0);
	i = 0;
	while (i < sim->config.number_of_coders)
	{
		sim->dongles[i].id = i;
		sim->dongles[i].holder = 0;
		sim->dongles[i].available_at = sim->start_time;
		heap_init(&sim->dongles[i].requests, sim->config.scheduler);
		if (pthread_mutex_init(&sim->dongles[i].mutex, 0) != 0)
		{
			destroy_dongles(sim);
			return (0);
		}
		sim->initialized_dongles++;
		i++;
	}
	return (1);
}

void	destroy_dongles(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->initialized_dongles)
	{
		heap_free(&sim->dongles[i].requests);
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		i++;
	}
	free(sim->dongles);
	sim->dongles = 0;
	sim->initialized_dongles = 0;
}

void	release_dongle(t_dongle *dongle, int cooldown)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->holder = 0;
	dongle->available_at = get_time_ms() + cooldown;
	pthread_mutex_unlock(&dongle->mutex);
}

int	dongle_is_free(t_dongle *dongle)
{
	int	is_free;

	pthread_mutex_lock(&dongle->mutex);
	is_free = (dongle->holder == 0 && get_time_ms() >= dongle->available_at);
	pthread_mutex_unlock(&dongle->mutex);
	return (is_free);
}
