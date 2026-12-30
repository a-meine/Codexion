/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   acquire.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 12:00:00 by ameine            #+#    #+#             */
/*   Updated: 2026/12/30 12:00:00 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	acquire_dongles(t_simulation *sim, t_coder *coder)
{
	t_request	*left_request;
	t_request	*right_request;

	pthread_mutex_lock(&sim->scheduler_mutex);
	if (sim->stop)
	{
		pthread_mutex_unlock(&sim->scheduler_mutex);
		return (0);
	}
	pthread_mutex_unlock(&sim->scheduler_mutex);
	if (!register_request(sim, coder))
		return (0);
	pthread_mutex_lock(&sim->scheduler_mutex);
	left_request = heap_peek(&sim->dongles[coder->left_dongle].requests);
	right_request = heap_peek(&sim->dongles[coder->right_dongle].requests);
	if (!left_request || !right_request
		|| left_request->coder_id != coder->id
		|| right_request->coder_id != coder->id)
	{
		pthread_mutex_unlock(&sim->scheduler_mutex);
		return (0);
	}
	pthread_mutex_unlock(&sim->scheduler_mutex);
	return (0);
}
