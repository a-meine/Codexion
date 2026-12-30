/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 12:01:48 by ameine            #+#    #+#             */
/*   Updated: 2026/12/30 12:01:49 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <limits.h>
#include <stdlib.h>

static int	heap_grow(t_heap *heap)
{
	t_request	*new_requests;
	int			new_capacity;
	int			i;

	if (heap->capacity > INT_MAX / 2)
		return (0);
	new_capacity = 4;
	if (heap->capacity > 0)
		new_capacity = heap->capacity * 2;
	new_requests = malloc(sizeof(t_request) * new_capacity);
	if (!new_requests)
		return (0);
	i = 0;
	while (i < heap->size)
	{
		new_requests[i] = heap->requests[i];
		i++;
	}
	free(heap->requests);
	heap->requests = new_requests;
	heap->capacity = new_capacity;
	return (1);
}

int	heap_push(t_heap *heap, t_request request)
{
	int	i;
	int	parent;

	if (heap->size == heap->capacity && !heap_grow(heap))
		return (0);
	i = heap->size;
	heap->size++;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!request_before(request, heap->requests[parent], heap->scheduler))
			break ;
		heap->requests[i] = heap->requests[parent];
		i = parent;
	}
	heap->requests[i] = request;
	return (1);
}

t_request	*heap_peek(t_heap *heap)
{
	if (heap->size == 0)
		return (0);
	return (&heap->requests[0]);
}

int	heap_pop(t_heap *heap, t_request *result)
{
	t_request	last;
	int			i;
	int			child;

	if (heap->size == 0)
		return (0);
	*result = heap->requests[0];
	heap->size--;
	last = heap->requests[heap->size];
	i = 0;
	while (i * 2 + 1 < heap->size)
	{
		child = i * 2 + 1;
		if (child + 1 < heap->size && request_before(heap->requests[child + 1],
				heap->requests[child], heap->scheduler))
			child++;
		if (!request_before(heap->requests[child], last, heap->scheduler))
			break ;
		heap->requests[i] = heap->requests[child];
		i = child;
	}
	heap->requests[i] = last;
	return (1);
}

void	heap_free(t_heap *heap)
{
	free(heap->requests);
	heap->requests = 0;
	heap->size = 0;
	heap->capacity = 0;
}
