/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 20:14:23 by okruhlia          #+#    #+#             */
/*   Updated: 2026/04/25 00:32:43 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	error_exit(const char *error)
{
	printf(RED"%s\n"RST, error);
	exit(EXIT_FAILURE);
}

void	print_status(t_coder *coder, t_status status)
{
	long	output_time;

	output_time = print_time(coder->table->start_time);
	safe_mtx_handler(&coder->table->write_mtx, LOCK);
	if (is_sim_finished(coder->table) && status != BURNOUT)
	{
		safe_mtx_handler(&coder->table->write_mtx, UNLOCK);
		return ;
	}
	if (status == TAKE_DONGLE)
		printf("%ld %d has taken a dongle\n", output_time, coder->coder_id);
	else if (status == COMPILING)
		printf("%ld %d is compiling\n", output_time, coder->coder_id);
	else if (status == DEBUGGING)
		printf("%ld %d is debugging\n", output_time, coder->coder_id);
	else if (status == REFACTORING)
		printf("%ld %d is refactoring\n", output_time, coder->coder_id);
	else if (status == BURNOUT)
		printf(RED"%ld %d burned out\n"RST, output_time, coder->coder_id);
	else
		error_exit("Wrong coder status!\n");
	safe_mtx_handler(&coder->table->write_mtx, UNLOCK);
}

//void	print_status(t_coder *coder, t_status status)
//{
//	long	time_now;
//	long	time_left;
//	long	last_compile;
//
//	safe_mtx_handler(&coder->table->write_mtx, LOCK);
//	if (is_sim_finished(coder->table))
//	{
//		safe_mtx_handler(&coder->table->write_mtx, UNLOCK);
//		return ;
//	}
//
//	time_now = get_time_ms() - coder->table->start_time;
//
//	safe_mtx_handler(&coder->coder_mtx, LOCK);
//	last_compile = coder->last_compile_time;
//	safe_mtx_handler(&coder->coder_mtx, UNLOCK);
//
//	time_left = coder->table->time_to_burnout - (get_time_ms() - last_compile);
//
//	if (status == TAKE_FIRST_DONGLE)
//		printf("%ld %d take first dongle\t[🔥 %ldms]\n",
//		time_now, coder->coder_id, time_left);
//	else if (status == TAKE_SECOND_DONGLE)
//		printf("%ld %d take second dongle\t[🔥 %ldms]\n",
//		time_now, coder->coder_id, time_left);
//	else if (status == COMPILING)
//		printf(GRN"%ld %d compiling\t\t[🔥 %ldms]\n"RST,
//		time_now, coder->coder_id, time_left);
//	else if (status == DEBUGGING)
//		printf(BLU"%ld %d debugging\n"RST, time_now, coder->coder_id);
//	else if (status == REFACTORING)
//		printf("%ld %d refactoring\n", time_now, coder->coder_id);
//	else if (status == BURNOUT)
//		printf(RED"%ld %d burned out!\n"RST, time_now, coder->coder_id);
//
//	safe_mtx_handler(&coder->table->write_mtx, UNLOCK);
//}

//void	debug_print_table_state(t_table *table)
//{
//	int i;
//	long time_now = get_time_ms() - table->start_time;
//
//	safe_mtx_handler(&table->write_mtx, LOCK);
//	printf(YEL"\n--- TABLE STATUS [%ld ms] ---\n" RST, time_now);
//
//	for (i = 0; i < table->nmb_of_coders; i++)
//	{
//		t_dongle *d = &table->dongles[i];
//		safe_mtx_handler(&d->dongle_mtx, LOCK);
//
//		printf("Dongle [%d]: ", i);
//		if (d->is_busy)
//			printf(RED"HELD by Coder %d"RST, d->holder_id);
//		else
//			printf(GRN"AVAILABLE     "RST);
//
//		printf(" | Ready: %-5ld | Queue: %ld coders waiting\n",
//			   d->ready_at, d->queue->list_len);
//
//		safe_mtx_handler(&d->dongle_mtx, UNLOCK);
//	}
//	printf(YEL "------------------------------------------\n\n" RST);
//	safe_mtx_handler(&table->write_mtx, UNLOCK);
//}
