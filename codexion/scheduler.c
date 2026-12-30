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
	sim->stop = 0;
	return (1);
}

void	destroy_scheduler(t_simulation *sim)
{
	pthread_cond_destroy(&sim->scheduler_cond);
	pthread_mutex_destroy(&sim->scheduler_mutex);
}

void	stop_simulation(t_simulation *sim)
{
	pthread_mutex_lock(&sim->scheduler_mutex);
	sim->stop = 1;
	pthread_cond_broadcast(&sim->scheduler_cond);
	pthread_mutex_unlock(&sim->scheduler_mutex);
}

static int	prepare_heap(t_heap *heap)
{
	if (heap->size == heap->capacity)
		return (heap_grow(heap));
	return (1);
}

int	register_request(t_simulation *sim, t_coder *coder)
{
	t_request	request;
	t_heap		*left;
	t_heap		*right;

	pthread_mutex_lock(&sim->scheduler_mutex);
	left = &sim->dongles[coder->left_dongle].requests;
	right = &sim->dongles[coder->right_dongle].requests;
	request.coder_id = coder->id;
	request.arrival_order = sim->next_request_order;
	request.deadline = coder->last_compile_start + sim->config.time_to_burnout;
	if (!prepare_heap(left) || (right != left && !prepare_heap(right)))
	{
		pthread_mutex_unlock(&sim->scheduler_mutex);
		return (0);
	}
	heap_push(left, request);
	if (right != left)
		heap_push(right, request);
	sim->next_request_order++;
	pthread_mutex_unlock(&sim->scheduler_mutex);
	return (1);
}
