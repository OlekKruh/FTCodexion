/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utilse_dongle.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/19 23:31:23 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/24 23:15:12 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	take_one_dongle(t_coder *coder, t_dongle *dongle)
{
	safe_mtx_handler(&dongle->dongle_mtx, LOCK);
	add_to_queue(coder, dongle->queue);
	while (!is_sim_finished(coder->table)
		&& (dongle->is_busy || !is_my_turn(coder, dongle->queue)))
		safe_cond_handler(&dongle->cond_var, &dongle->dongle_mtx, WAIT);
	if (is_sim_finished(coder->table))
	{
		safe_mtx_handler(&dongle->dongle_mtx, UNLOCK);
		return ;
	}
	remove_from_queue(dongle->queue);
	dongle->holder_id = coder->coder_id;
	dongle->is_busy = true;
	safe_mtx_handler(&dongle->dongle_mtx, UNLOCK);
	while (get_time_ms() < dongle->ready_at)
	{
		if (is_sim_finished(coder->table))
			return ;
		usleep(500);
	}
}

void	release_one_dongle(t_coder *coder, t_dongle *dongle)
{
	safe_mtx_handler(&dongle->dongle_mtx, LOCK);
	dongle->is_busy = false;
	dongle->ready_at = get_time_ms() + coder->table->dongle_cooldown;
	safe_cond_handler(&dongle->cond_var, NULL, BROADCAST);
	safe_mtx_handler(&dongle->dongle_mtx, UNLOCK);
}

//bool	db_is_dongle_available(t_coder *coder, t_dongle *dongle)
//{
//	bool	available;
//
//	safe_mtx_handler(&dongle->dongle_mtx, LOCK);
//	available = (!dongle->is_busy
//			&& get_time_ms() >= dongle->ready_at
//			&& is_my_turn(coder, dongle->queue));
//	safe_mtx_handler(&dongle->dongle_mtx, UNLOCK);
//	return (available);
//}
