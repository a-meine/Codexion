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
	pthread_mutex_destroy(&sim.log_mutex);
	return (0);
}
