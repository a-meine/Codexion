/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 12:01:38 by ameine            #+#    #+#             */
/*   Updated: 2026/12/30 12:01:39 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stddef.h>
# include <pthread.h>

typedef enum e_scheduler
{
	SCHEDULER_FIFO,
	SCHEDULER_EDF
}	t_scheduler;

typedef struct s_config
{
	int			number_of_coders;
	int			time_to_burnout;
	int			time_to_compile;
	int			time_to_debug;
	int			time_to_refactor;
	int			number_of_compiles_required;
	int			dongle_cooldown;
	t_scheduler	scheduler;
}	t_config;

typedef struct s_request
{
	int			coder_id;
	long long	arrival_order;
	long long	deadline;
}	t_request;

typedef struct s_heap
{
	t_request	*requests;
	int			size;
	int			capacity;
	t_scheduler	scheduler;
}	t_heap;

typedef struct s_dongle
{
	int				id;
	int				holder;
	long long		available_at;
	pthread_mutex_t	mutex;
	t_heap			requests;
}	t_dongle;

typedef struct s_coder
{
	int			id;
	int			left_dongle;
	int			right_dongle;
	long long	last_compile_start;
	int			compiles_done;
}	t_coder;

typedef struct s_simulation
{
	t_config		config;
	long long		start_time;
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	scheduler_mutex;
	pthread_cond_t	scheduler_cond;
	long long		next_request_order;
	int				stop;
	t_dongle		*dongles;
	int				initialized_dongles;
	t_coder			*coders;
}	t_simulation;

int			ft_strncmp(const char *s1, const char *s2, size_t n);
int			parse_args(int argc, char **argv, t_config *config);
int			request_before(t_request first, t_request second,
				t_scheduler scheduler);
void		heap_init(t_heap *heap, t_scheduler scheduler);
int			heap_grow(t_heap *heap);
int			heap_push(t_heap *heap, t_request request);
t_request	*heap_peek(t_heap *heap);
int			heap_pop(t_heap *heap, t_request *result);
void		heap_free(t_heap *heap);
int			init_dongles(t_simulation *sim);
void		destroy_dongles(t_simulation *sim);
void		release_dongle(t_dongle *dongle, int cooldown);
int			dongle_is_free(t_dongle *dongle);
int			init_coders(t_simulation *sim);
void		destroy_coders(t_simulation *sim);
int			init_scheduler(t_simulation *sim);
void		destroy_scheduler(t_simulation *sim);
void		stop_simulation(t_simulation *sim);
int			register_request(t_simulation *sim, t_coder *coder);
int			acquire_dongles(t_simulation *sim, t_coder *coder);
long long	get_time_ms(void);
void		print_state(t_simulation *sim, int coder_id, const char *message);

#endif
