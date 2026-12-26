/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   screen_game_hud.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:25:31 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:27:43 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	fill_pop_buf(t_app *app, int *pbuf, int *pn)
{
	int	ph;
	int	pstart;
	int	i;

	ph = app->pop_count;
	if (ph > POP_HISTORY_LEN)
		pstart = ph - POP_HISTORY_LEN;
	else
		pstart = 0;
	*pn = ph - pstart;
	if (*pn > POP_HISTORY_LEN)
		*pn = POP_HISTORY_LEN;
	i = 0;
	while (i < *pn)
	{
		pbuf[i] = app->pop_history[(pstart + i) % POP_HISTORY_LEN];
		i++;
	}
}

static void	draw_screen_game_hud(t_app *app)
{
	Vector2	mpos;
	int		pbuf[POP_HISTORY_LEN];
	int		pn;
	int		gx;
	int		gy;

	mpos = GetMousePosition();
	gx = (int)floorf((mpos.x - app->cam.offset.x) / app->cam.zoom);
	gy = (int)floorf((mpos.y - app->cam.offset.y) / app->cam.zoom);
	fill_pop_buf(app, pbuf, &pn);
	ui_draw_hud((t_hud_info){app->generation, app->running, app->speed,
		map_alive_count(&app->map), gx, gy, pbuf, pn, app->pop_max});
}

static void	handle_toolbar_select(t_app *app, t_ui_action act)
{
	if (act == UI_ACTION_COPY_ZONE)
	{
		app->running = false;
		app->copy_select_mode = true;
		app->copy_select_drag = false;
		app->clear_select_mode = false;
		app->paste_mode = false;
	}
	else if (act == UI_ACTION_CLEAR_ZONE)
	{
		app->running = false;
		app->clear_select_mode = true;
		app->clear_select_drag = false;
		app->copy_select_mode = false;
		app->paste_mode = false;
	}
	else if (act == UI_ACTION_PASTE)
		toolbar_act_paste(app);
}

void	draw_screen_game(t_app *app)
{
	t_ui_action	act;

	act = ui_draw_toolbar(app->running, &app->speed, app->theme_idx);
	handle_toolbar_action(app, act);
	if (!app->show_hud)
		return ;
	draw_screen_game_hud(app);
}

void	handle_toolbar_act2(t_app *app, t_ui_action act)
{
	if (act == UI_ACTION_MENU)
	{
		app->was_running = app->running;
		app->running = false;
		app->screen = SCREEN_MENU;
	}
	else if (act == UI_ACTION_CENTER)
	{
		app->cam.offset.x = GetScreenWidth() / 2.0f;
		app->cam.offset.y = GetScreenHeight() / 2.0f;
	}
	else if (act == UI_ACTION_UNDO)
	{
		app->running = false;
		pop_undo(app);
	}
	handle_toolbar_toggle(app, act);
	handle_toolbar_select(app, act);
}
