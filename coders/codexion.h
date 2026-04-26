/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 23:30:50 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/25 01:11:47 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <limits.h>
# include <stdbool.h>
# include <sys/time.h>
# include <errno.h>

/*
 * ANSI Text Colors
 */
# define RST "\033[0m"
# define RED "\033[1;31m"
# define GRN "\033[1;32m"
# define BLU "\033[1;34m"
//# define YEL "\033[1;33m"

//*** Structures ***
typedef pthread_mutex_t	t_mtx;
typedef struct s_dongle	t_dongle;
typedef struct s_coder	t_coder;
typedef struct s_table	t_table;
typedef struct s_queue	t_queue;

/*
 * OPCODE
 * For threads and mutex functions
 */
typedef enum e_opcode
{
	LOCK,
	UNLOCK,
	INIT,
	DESTROY,
	CREATE,
	JOIN,
	DETACH,
	WAIT,
	BROADCAST,
}	t_opcode;

/*
 * Coder Status
 */
typedef enum e_status
{
	TAKE_DONGLE,
	COMPILING,
	DEBUGGING,
	REFACTORING,
	BURNOUT,
}	t_status;

/*
 * Queue
 */
struct s_queue
{
	int		*list;
	long	list_len;
	t_mtx	list_mtx;
};

/*
 * Dongle
 */
struct s_dongle
{
	t_mtx			dongle_mtx;
//	int				db_dongle_id;
	long			ready_at;
	bool			is_busy;
	int				holder_id;
	pthread_cond_t	cond_var;
	t_queue			*queue;
};

/*
 * Coder
 */
struct s_coder
{
	int			coder_id;
	bool		fin_work;
//	bool		burnout;
	long		compiles_counter;
	t_table		*table;

	t_dongle	*first_dongle;
	t_dongle	*second_dongle;
	long		last_compile_time;
	pthread_t	thread_id;
	t_mtx		coder_mtx;
};

/*
 * Table
 * for inputs from command line
 */
struct s_table
{
	long		nmb_of_coders;
	long		nmr_of_dongles;
	long		time_to_burnout;
	long		time_to_compile;
	long		time_to_debug;
	long		time_to_refactor;
	long		nmb_of_compiles_rqrd;
	long		dongle_cooldown;
	char		*scheduler_type;

	bool		all_threads_ready;
	bool		dead_or_finish;
	t_coder		*coders;
	t_dongle	*dongles;
	t_mtx		write_mtx;
	t_mtx		state_mtx;

	pthread_t	monitor_thread;
	long		start_time;
};

// *** Prototypes ***
// * Main Functions *
void	parse_data(t_table *table, char **av);
void	init_data(t_table *table);
void	run_simulation(t_table *table);
void	clean_aftermess(t_table *table);

// * Coder Routine *
void	coder_take_dongles(t_coder *coder);
void	coder_compile(t_coder *coder);
void	coder_release_dongles(t_coder *coder);
void	coder_debug(t_coder *coder);
void	coder_refactoring(t_coder *coder);

// * Monitor Routine *
bool	check_death(t_coder *coder);
bool	check_all_finished(t_table *table);

// * Utils *
void	error_exit(const char *error);
void	print_status(t_coder *coder, t_status status);
//void	debug_print_table_state(t_table *table);

// * Utils time *
long	get_time_ms(void);
long	get_time_to_burnout(t_coder *coder);
long	print_time(long start_time);
void	precise_sleep_ms(long ms, t_table *table);

// * Utils Threads *
void	wait_all_threads(t_table *table);

// * Utils Queue *
void	remove_from_queue(t_queue *queue);
bool	is_my_turn(t_coder *coder, t_queue *queue);
void	add_to_queue(t_coder *coder, t_queue *queue);

// * Utils Dongles *
void	take_one_dongle(t_coder *coder, t_dongle *dongle);
void	release_one_dongle(t_coder *coder, t_dongle *dongle);
//bool	debug_is_dongle_available(t_coder *coder, t_dongle *dongle);

// * Getter & Setter
void	set_bool(t_mtx *mutex, bool *dest, bool value);
void	set_long(t_mtx *mutex, long *dest, long value);
bool	get_bool(t_mtx *mutex, bool *value);
long	get_long(t_mtx *mutex, long *value);
bool	is_sim_finished(t_table *table);

// * Safe Functions *
void	*safe_malloc(size_t size);
void	safe_mtx_handler(t_mtx *mutex, t_opcode opcode);
void	safe_cond_handler(pthread_cond_t *cond, t_mtx *mutex, t_opcode opcode);
void	safe_threads_handler(pthread_t *thread,
			void *(*func)(void *), void *data, t_opcode opcode);

#endif