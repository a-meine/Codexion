/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 12:01:07 by ameine            #+#    #+#             */
/*   Updated: 2026/12/30 12:01:08 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>

int	main(int argc, char **argv)
{
	t_simulation	sim;

	if (!parse_args(argc, argv, &sim.config))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	if (pthread_mutex_init(&sim.log_mutex, 0) != 0)
	{
		write(2, "Error\n", 6);
		return (1);
	}
	sim.start_time = get_time_ms();
	if (!init_dongles(&sim))
	{
		pthread_mutex_destroy(&sim.log_mutex);
		write(2, "Error\n", 6);
		return (1);
	}
	destroy_dongles(&sim);
	pthread_mutex_destroy(&sim.log_mutex);
	return (0);
}
