/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_set.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 20:28:48 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/19 19:23:10 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	set_bool(t_mtx *mutex, bool *dest, bool value)
{
	safe_mtx_handler(mutex, LOCK);
	*dest = value;
	safe_mtx_handler(mutex, UNLOCK);
}

void	set_long(t_mtx *mutex, long *dest, long value)
{
	safe_mtx_handler(mutex, LOCK);
	*dest = value;
	safe_mtx_handler(mutex, UNLOCK);
}

bool	get_bool(t_mtx *mutex, bool *value)
{
	bool	res;

	safe_mtx_handler(mutex, LOCK);
	res = *value;
	safe_mtx_handler(mutex, UNLOCK);
	return (res);
}

long	get_long(t_mtx *mutex, long *value)
{
	long	res;

	safe_mtx_handler(mutex, LOCK);
	res = *value;
	safe_mtx_handler(mutex, UNLOCK);
	return (res);
}

bool	is_sim_finished(t_table *table)
{
	return (get_bool(&table->state_mtx, &table->dead_or_finish));
}
