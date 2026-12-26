/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   screen_random.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:28:33 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:30:40 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	handle_random_result(t_app *app)
{
	if (app->rand_state.confirmed)
	{
		push_undo(app);
		apply_random_fill(&app->map, &app->rand_state);
		app->rand_state = (t_random_state){0};
		app->running = false;
		app->screen = SCREEN_GAME;
	}
	if (app->rand_state.cancelled || IsKeyPressed(KEY_ESCAPE))
	{
		app->rand_state = (t_random_state){0};
		app->running = false;
		app->screen = SCREEN_GAME;
	}
}

static void	draw_screen_random_body(t_app *app)
{
	if (app->rand_state.phase == 0)
	{
		if (app->rand_state.dragging)
			draw_screen_random_sel(app);
		else
			draw_selection_info_box((t_sel_box){"Random", 0, 0, -1, -1, 0});
	}
	ui_draw_random_overlay(&app->rand_state, app->cam);
	handle_random_result(app);
}

static void	get_rand_bounds(t_app *app, t_rect *out)
{
	if (app->rand_state.x0 < app->rand_state.x1)
		out->xa = app->rand_state.x0;
	else
		out->xa = app->rand_state.x1;
	if (app->rand_state.x0 > app->rand_state.x1)
		out->xb = app->rand_state.x0;
	else
		out->xb = app->rand_state.x1;
	if (app->rand_state.y0 < app->rand_state.y1)
		out->ya = app->rand_state.y0;
	else
		out->ya = app->rand_state.y1;
	if (app->rand_state.y0 > app->rand_state.y1)
		out->yb = app->rand_state.y0;
	else
		out->yb = app->rand_state.y1;
}

static void	draw_rand_rect(t_rect r, t_camera2d_gol cam)
{
	float	sx;
	float	sy;
	float	rw;
	float	rh;

	sx = r.xa * cam.zoom + cam.offset.x;
	sy = r.ya * cam.zoom + cam.offset.y;
	rw = (r.xb - r.xa + 1) * cam.zoom;
	rh = (r.yb - r.ya + 1) * cam.zoom;
	DrawRectangle((int)sx, (int)sy, (int)rw, (int)rh,
		(Color){221, 185, 60, 40});
	DrawRectangleLinesEx((Rectangle){sx, sy, rw, rh}, 2.0f,
		(Color){221, 185, 60, 200});
}

void	draw_screen_random(t_app *app)
{
	float		wheel;
	t_ui_action	act;

	handle_pan(app);
	wheel = GetMouseWheelMove();
	if (wheel != 0)
		apply_zoom(app, wheel);
	if (IsKeyPressed(app->keys.toggle_grid))
		app->show_grid = !app->show_grid;
	act = ui_draw_toolbar(app->running, &app->speed, app->theme_idx);
	if (act == UI_ACTION_MENU)
	{
		app->rand_state = (t_random_state){0};
		app->screen = SCREEN_MENU;
		app->menu_just_opened = true;
		return ;
	}
	draw_screen_random_body(app);
}
