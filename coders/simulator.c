/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulator.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 20:05:58 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/25 00:08:09 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*monitor_routine(void *data)
{
	t_table	*table;
	int		i;

	table = (t_table *)data;
	wait_all_threads(table);
	while (1)
	{
		i = -1;
		while (++i < table->nmb_of_coders)
		{
			if (check_death(&table->coders[i]))
				return (NULL);
		}
		if (check_all_finished(table))
			return (NULL);
		precise_sleep_ms(1000, table);
	}
}

void	*coder_routine(void *data)
{
	t_coder	*coder;

	coder = (t_coder *)data;
	wait_all_threads(coder->table);
	while (!is_sim_finished(coder->table))
	{
		coder_take_dongles(coder);
		coder_compile(coder);
		coder_release_dongles(coder);
		coder_debug(coder);
		coder_refactoring(coder);
	}
	return (NULL);
}

void	run_simulation(t_table *table)
{
	int	i;

	if (table->nmb_of_coders == 0)
		return ;
	else
	{
		safe_threads_handler(&table->monitor_thread, monitor_routine,
			table, CREATE);
		i = -1;
		while (++i < table->nmb_of_coders)
			safe_threads_handler(&table->coders[i].thread_id, coder_routine,
				&table->coders[i], CREATE);
	}
	table->start_time = get_time_ms();
	i = -1;
	while (++i < table->nmb_of_coders)
		table->coders[i].last_compile_time = table->start_time;
	set_bool(&table->state_mtx, &table->all_threads_ready, true);
	safe_threads_handler(&table->monitor_thread, NULL, NULL, JOIN);
	i = -1;
	while (++i < table->nmb_of_coders)
		safe_threads_handler(&table->coders[i].thread_id, NULL, NULL, JOIN);
}
