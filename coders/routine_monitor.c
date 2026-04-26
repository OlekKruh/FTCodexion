/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_monitor.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 22:39:29 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/25 01:17:45 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	kill_simulation(t_coder *coder)
{
	int	j;

	set_bool(&coder->table->state_mtx, &coder->table->dead_or_finish, true);
	print_status(coder, BURNOUT);
	safe_mtx_handler(&coder->table->write_mtx, LOCK);
	printf(RED"\n=== CODERS ARE MISSING THE DEADLINE ===\n"RST);
	safe_mtx_handler(&coder->table->write_mtx, UNLOCK);
	j = -1;
	while (++j < coder->table->nmr_of_dongles)
	{
		safe_mtx_handler(&coder->table->dongles[j].dongle_mtx, LOCK);
		safe_cond_handler(&coder->table->dongles[j].cond_var,
			&coder->table->dongles[j].dongle_mtx, BROADCAST);
		safe_mtx_handler(&coder->table->dongles[j].dongle_mtx, UNLOCK);
	}
}

static bool	is_coder_safe(t_coder *coder)
{
	bool	has_all;

	safe_mtx_handler(&coder->first_dongle->dongle_mtx, LOCK);
	safe_mtx_handler(&coder->second_dongle->dongle_mtx, LOCK);
	has_all = (coder->first_dongle->holder_id == coder->coder_id
			&& coder->second_dongle->holder_id == coder->coder_id);
	safe_mtx_handler(&coder->second_dongle->dongle_mtx, UNLOCK);
	safe_mtx_handler(&coder->first_dongle->dongle_mtx, UNLOCK);
	return (has_all);
}

bool	check_death(t_coder *coder)
{
	long	deadline;
	long	now;

	now = get_time_ms();
	deadline = coder->last_compile_time + coder->table->time_to_burnout;
	if (now > deadline)
	{
		if (is_coder_safe(coder))
			return (false);
		kill_simulation(coder);
		return (true);
	}
	return (false);
}

bool	check_all_finished(t_table *table)
{
	int	i;
	int	finished_count;

	if (!table->nmb_of_compiles_rqrd)
		error_exit("Cant find required compilation quantity.");
	finished_count = 0;
	i = -1;
	while (++i < table->nmb_of_coders)
	{
		if (get_bool(&table->coders[i].coder_mtx, &table->coders[i].fin_work))
			finished_count++;
	}
	if (finished_count == table->nmb_of_coders)
	{
		set_bool(&table->write_mtx, &table->dead_or_finish, true);
		safe_mtx_handler(&table->write_mtx, LOCK);
		printf(GRN"\n=== ALL CODERS SUCCESSFULLY FINISHED PROJECT ===\n"RST);
		safe_mtx_handler(&table->write_mtx, UNLOCK);
		return (true);
	}
	return (false);
}
