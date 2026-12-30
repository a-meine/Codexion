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

typedef struct s_simulation
{
	t_config		config;
	long long		start_time;
	pthread_mutex_t	log_mutex;
}	t_simulation;

int			ft_strncmp(const char *s1, const char *s2, size_t n);
int			parse_args(int argc, char **argv, t_config *config);
long long	get_time_ms(void);
void		print_state(t_simulation *sim, int coder_id, const char *message);

#endif
