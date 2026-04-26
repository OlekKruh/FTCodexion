/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_time.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/19 19:41:14 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/22 01:16:04 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) == -1)
		error_exit("Failed to get time.");
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

long	get_time_to_burnout(t_coder *coder)
{
	long	last_compile;
	long	time_passed;

	last_compile = get_long(&coder->coder_mtx, &coder->last_compile_time);
	time_passed = get_time_ms() - last_compile;
	return (coder->table->time_to_burnout - time_passed);
}

long	print_time(long start_time)
{
	long	current_ms;

	current_ms = get_time_ms() - start_time;
	return (current_ms);
}

void	precise_sleep_ms(long ms, t_table *table)
{
	long	start;

	start = get_time_ms();
	while ((get_time_ms() - start) < ms)
	{
		if (is_sim_finished(table))
			break ;
		usleep(500);
	}
}
