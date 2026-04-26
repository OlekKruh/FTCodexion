/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleaner.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 23:28:59 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/19 23:20:54 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	queue_cleanup(t_table *table, int don_pos)
{
	safe_mtx_handler(&table->dongles[don_pos].queue->list_mtx, DESTROY);
	free(table->dongles[don_pos].queue->list);
	free(table->dongles[don_pos].queue);
}

static void	dongle_cleanup(t_table *table)
{
	int	i;

	i = -1;
	while (++i < table->nmr_of_dongles)
	{
		safe_cond_handler(&table->dongles[i].cond_var, NULL, DESTROY);
		safe_mtx_handler(&table->dongles[i].dongle_mtx, DESTROY);
		queue_cleanup(table, i);
	}
}

static void	coders_cleanup(t_table *table)
{
	int	i;

	i = -1;
	while (++i < table->nmb_of_coders)
		safe_mtx_handler(&table->coders[i].coder_mtx, DESTROY);
}

void	clean_aftermess(t_table *table)
{
	safe_mtx_handler(&table->write_mtx, DESTROY);
	safe_mtx_handler(&table->state_mtx, DESTROY);
	dongle_cleanup(table);
	free(table->dongles);
	coders_cleanup(table);
	free(table->coders);
}
