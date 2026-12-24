/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app_undo.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 07:17:39 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/24 22:04:28 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "app.h"

void	recalc_pop_max(t_app *app)
{
	int	i;
	int	n;
	int	idx;
	int	max_v;

	max_v = 0;
	if (app->pop_count < POP_HISTORY_LEN)
		n = app->pop_count;
	else
		n = POP_HISTORY_LEN;
	i = 0;
	while (i < n)
	{
		idx = (app->pop_count - n + i) % POP_HISTORY_LEN;
		if (app->pop_history[idx] > max_v)
			max_v = app->pop_history[idx];
		i++;
	}
	app->pop_max = max_v;
}

void	push_undo(t_app *app)
{
	int	slot;

	slot = app->undo_head;
	if (app->undo_valid[slot])
	{
		map_free(&app->undo_stack[slot]);
		app->undo_valid[slot] = false;
	}
	map_init(&app->undo_stack[slot]);
	map_copy(&app->undo_stack[slot], &app->map);
	app->undo_valid[slot] = true;
	app->undo_head = (app->undo_head + 1) % UNDO_LEN;
	if (app->undo_count < UNDO_LEN)
		app->undo_count++;
}

void	pop_undo(t_app *app)
{
	int	slot;

	if (app->undo_count == 0)
		return ;
	app->undo_head = (app->undo_head - 1 + UNDO_LEN) % UNDO_LEN;
	app->undo_count--;
	slot = app->undo_head;
	if (!app->undo_valid[slot])
		return ;
	map_free(&app->map);
	app->map = app->undo_stack[slot];
	app->undo_valid[slot] = false;
	map_remove_dead(&app->map);
	recalc_pop_max(app);
}
