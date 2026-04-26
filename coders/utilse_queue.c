/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utilse_queue.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/19 19:46:52 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/22 21:38:05 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	add_to_edf_list(t_coder *coder, t_queue *queue)
{
	long	my_burnout;
	long	pos;
	long	queue_id;
	t_coder	*queue_coder;

	my_burnout = get_time_to_burnout(coder);
	pos = queue->list_len;
	while (pos > 0)
	{
		queue_id = queue->list[pos - 1];
		queue_coder = &coder->table->coders[queue_id -1];
		if (get_time_to_burnout(queue_coder) > my_burnout)
		{
			queue->list[pos] = queue->list[pos - 1];
			pos--;
		}
		else
			break ;
	}
	queue->list[pos] = coder->coder_id;
}

void	add_to_queue(t_coder *coder, t_queue *queue)
{
	safe_mtx_handler(&queue->list_mtx, LOCK);
	if (strcmp(coder->table->scheduler_type, "fifo") == 0)
		queue->list[queue->list_len] = coder->coder_id;
	else if (strcmp(coder->table->scheduler_type, "edf") == 0)
		add_to_edf_list(coder, queue);
	queue->list_len++;
	safe_mtx_handler(&queue->list_mtx, UNLOCK);
}

bool	is_my_turn(t_coder *coder, t_queue *queue)
{
	bool	is_mine;

	safe_mtx_handler(&queue->list_mtx, LOCK);
	is_mine = (queue->list_len > 0 && queue->list[0] == coder->coder_id);
	safe_mtx_handler(&queue->list_mtx, UNLOCK);
	return (is_mine);
}

void	remove_from_queue(t_queue *queue)
{
	int	i;

	i = -1;
	safe_mtx_handler(&queue->list_mtx, LOCK);
	while (++i < queue->list_len - 1)
		queue->list[i] = queue->list[i + 1];
	queue->list_len--;
	safe_mtx_handler(&queue->list_mtx, UNLOCK);
}
