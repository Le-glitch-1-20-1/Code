/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   screen_save_zone.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:31:48 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 23:01:00 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	draw_screen_save_zone_rect(t_app *app)
{
	float	sx;
	float	sy;
	float	rw;
	float	rh;

	sx = app->save_zone.x0 * app->cam.zoom + app->cam.offset.x;
	sy = app->save_zone.y0 * app->cam.zoom + app->cam.offset.y;
	rw = (app->save_zone.x1 - app->save_zone.x0 + 1) * app->cam.zoom;
	rh = (app->save_zone.y1 - app->save_zone.y0 + 1) * app->cam.zoom;
	DrawRectangle((int)sx, (int)sy, (int)rw, (int)rh,
		(Color){221, 185, 60, 25});
	DrawRectangleLinesEx((Rectangle){sx, sy, rw, rh}, 2.0f,
		(Color){221, 185, 60, 200});
}

static void	handle_save_zone_ready(t_app *app, const char *out_path)
{
	t_rect	r;

	if (system("mkdir -p assets") != 0)
	{
	}
	r = (t_rect){app->save_zone.x0, app->save_zone.y0,
		app->save_zone.x1, app->save_zone.y1};
	save_zone_rle(out_path, &app->map, r);
	app->running = false;
	app->screen = SCREEN_GAME;
}

static void	draw_screen_save_zone_body(t_app *app)
{
	char	out_path[256];
	bool	ready;

	if (app->save_zone.phase == 1)
		draw_screen_save_zone_rect(app);
	out_path[0] = 0;
	ready = ui_draw_save_zone(&app->save_zone, app->cam,
			out_path, sizeof(out_path));
	if (ready)
		handle_save_zone_ready(app, out_path);
	else if (app->save_zone.cancelled)
	{
		app->running = false;
		app->screen = SCREEN_GAME;
	}
}

void	draw_screen_save_zone(t_app *app)
{
	t_ui_action	act;

	handle_pan(app);
	if (IsKeyPressed(app->keys.toggle_grid))
		app->show_grid = !app->show_grid;
	act = ui_draw_toolbar(app->running, &app->speed, app->theme_idx);
	if (act == UI_ACTION_MENU)
	{
		app->save_zone = (t_save_zone_state){0};
		app->screen = SCREEN_MENU;
		app->menu_just_opened = true;
		return ;
	}
	draw_screen_save_zone_body(app);
}

static int	save_zone_rle(const char *path, const t_chunk_map *src, t_rect r)
{
	t_chunk_map	tmp;
	int			res;
	int			x;
	int			y;

	map_init(&tmp);
	y = r.ya;
	while (y <= r.yb)
	{
		x = r.xa;
		while (x <= r.xb)
		{
			if (get_cell_global(src, x, y))
				set_cell_global(&tmp, x - r.xa, y - r.ya, 1);
			x++;
		}
		y++;
	}
	res = save_rle(path, &tmp);
	map_free(&tmp);
	return (res);
}
