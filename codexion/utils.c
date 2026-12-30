/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 12:01:44 by ameine            #+#    #+#             */
/*   Updated: 2026/12/30 12:01:45 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>
#include <sys/time.h>

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	if (n == 0)
		return (0);
	i = 1;
	while (*s1 && *s2 && i < n)
	{
		if (((unsigned char)*s1 - (unsigned char)*s2) > 0)
			return (1);
		if (((unsigned char)*s1 - (unsigned char)*s2) < 0)
			return (-1);
		s1++;
		s2++;
		i++;
	}
	if (*s1 == *s2)
		return (0);
	if (*s1 && *s2 == '\0')
		return (1);
	if (*s2 && *s1 == '\0')
		return (-1);
	else
		return ((unsigned char)*s1 - (unsigned char)*s2);
}

int	request_before(t_request first, t_request second, t_scheduler scheduler)
{
	if (scheduler == SCHEDULER_EDF && first.deadline != second.deadline)
		return (first.deadline < second.deadline);
	if (first.arrival_order != second.arrival_order)
		return (first.arrival_order < second.arrival_order);
	return (first.coder_id < second.coder_id);
}

void	heap_init(t_heap *heap, t_scheduler scheduler)
{
	heap->requests = 0;
	heap->size = 0;
	heap->capacity = 0;
	heap->scheduler = scheduler;
}

long long	get_time_ms(void)
{
	struct timeval	time;

	gettimeofday(&time, 0);
	return ((long long)time.tv_sec * 1000 + time.tv_usec / 1000);
}

void	print_state(t_simulation *sim, int coder_id, const char *message)
{
	long long	timestamp;

	pthread_mutex_lock(&sim->log_mutex);
	timestamp = get_time_ms() - sim->start_time;
	printf("%lld %d %s\n", timestamp, coder_id, message);
	pthread_mutex_unlock(&sim->log_mutex);
}
