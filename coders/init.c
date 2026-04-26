/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 15:55:33 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/24 22:41:21 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	queue_init(t_table *table, int don_pos)
{
	table->dongles[don_pos].queue = safe_malloc(sizeof(t_queue));
	table->dongles[don_pos].queue->list = safe_malloc(sizeof(int)
			* table->nmb_of_coders);
	table->dongles[don_pos].queue->list_len = 0;
	safe_mtx_handler(&table->dongles[don_pos].queue->list_mtx, INIT);
}

static void	dongles_init(t_table *table)
{
	int	i;

	i = -1;
	while (++i < table->nmr_of_dongles)
	{
		safe_mtx_handler(&table->dongles[i].dongle_mtx, INIT);
		safe_cond_handler(&table->dongles[i].cond_var, NULL, INIT);
		table->dongles[i].ready_at = 0;
		table->dongles[i].is_busy = false;
		queue_init(table, i);
	}
}

static void	assign_dongles(t_coder *coder, t_dongle *dongles, int coder_pos)
{
	int	nmb_of_coders;

	nmb_of_coders = coder->table->nmb_of_coders;
	if (coder->coder_id % 2 == 0)
	{
		coder->first_dongle = &dongles[coder_pos];
		coder->second_dongle = &dongles[(coder_pos + 1) % nmb_of_coders];
	}
	else
	{
		coder->first_dongle = &dongles[(coder_pos + 1) % nmb_of_coders];
		coder->second_dongle = &dongles[coder_pos];
	}
}

static void	coders_init(t_table *table)
{
	int		i;
	t_coder	*coder;

	i = -1;
	while (++i < table->nmb_of_coders)
	{
		coder = table->coders + i;
		coder->coder_id = i + 1;
		coder->fin_work = false;
		coder->compiles_counter = 0;
		coder->table = table;
		safe_mtx_handler(&coder->coder_mtx, INIT);
		assign_dongles(coder, table->dongles, i);
	}
}

void	init_data(t_table *table)
{
	table->dead_or_finish = false;
	table->all_threads_ready = false;
	table->coders = safe_malloc(sizeof(t_coder) * table->nmb_of_coders);
	table->dongles = safe_malloc(sizeof(t_dongle) * table->nmr_of_dongles);
	safe_mtx_handler(&table->write_mtx, INIT);
	safe_mtx_handler(&table->state_mtx, INIT);
	dongles_init(table);
	coders_init(table);
}
