#include "codexion.h"
#include <limits.h>
#include <string.h>

// convert to int if possible and assign it to the pointer
// else returns 0
static unsigned char	get_number(const char *str, int *number)
{
	long	result;
	int		i;

	if (str[0] == '\0')
		return (0);
	result = 0;
	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		result = result * 10 + (str[i] - '0');
		if (result > INT_MAX)
			return (0);
		i++;
	}
	*number = (int)result;
	return (1);
}

static int	parse_numbers(char **argv, t_config *config)
{
	if (!get_number(argv[1], &config->number_of_coders))
		return (0);
	if (!get_number(argv[2], &config->time_to_burnout))
		return (0);
	if (!get_number(argv[3], &config->time_to_compile))
		return (0);
	if (!get_number(argv[4], &config->time_to_debug))
		return (0);
	if (!get_number(argv[5], &config->time_to_refactor))
		return (0);
	if (!get_number(argv[6], &config->number_of_compiles_required))
		return (0);
	if (!get_number(argv[7], &config->dongle_cooldown))
		return (0);
	if (config->number_of_coders < 1)
		return (0);
	return (1);
}

int	parse_args(int argc, char **argv, t_config *config)
{
	if (argc != 9)
		return (0);
	if (!parse_numbers(argv, config))
		return (0);
	if (strcmp(argv[8], "fifo") == 0)
		config->scheduler = SCHEDULER_FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		config->scheduler = SCHEDULER_EDF;
	else
		return (0);
	return (1);
}
