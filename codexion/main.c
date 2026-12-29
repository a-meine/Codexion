#include "codexion.h"
#include <unistd.h>

int	main(int argc, char **argv)
{
	t_config	config;

	if (!parse_args(argc, argv, &config))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	return (0);
}
