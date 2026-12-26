/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   select_clear.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 16:39:08 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 16:41:49 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	get_clear_bounds(t_app *app, t_rect *out)
{
	minmax_clear(app, out);
}

static void	clear_select_apply(t_app *app)
{
	t_rect	r;
	int		x;
	int		y;

	get_clear_bounds(app, &r);
	push_undo(app);
	y = r.ya;
	while (y <= r.yb)
	{
		x = r.xa;
		while (x <= r.xb)
		{
			set_cell_global(&app->map, x, y, 0);
			x++;
		}
		y++;
	}
	map_remove_dead(&app->map);
	app->clear_select_mode = false;
	app->clear_select_drag = false;
}

void	minmax_clear(t_app *app, t_rect *out)
{
	if (app->clear_x0 < app->clear_x1)
		out->xa = app->clear_x0;
	else
		out->xa = app->clear_x1;
	if (app->clear_y0 < app->clear_y1)
		out->ya = app->clear_y0;
	else
		out->ya = app->clear_y1;
	if (app->clear_x0 > app->clear_x1)
		out->xb = app->clear_x0;
	else
		out->xb = app->clear_x1;
	if (app->clear_y0 > app->clear_y1)
		out->yb = app->clear_y0;
	else
		out->yb = app->clear_y1;
}

void	handle_clear_select(t_app *app, Vector2 mouse, bool on_ui)
{
	int	gx;
	int	gy;

	if (!app->clear_select_mode || on_ui || app->mid_panning)
		return ;
	gx = (int)floorf((mouse.x - app->cam.offset.x) / app->cam.zoom);
	gy = (int)floorf((mouse.y - app->cam.offset.y) / app->cam.zoom);
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
	{
		app->clear_select_drag = true;
		app->clear_x0 = gx;
		app->clear_y0 = gy;
		app->clear_x1 = gx;
		app->clear_y1 = gy;
	}
	if (app->clear_select_drag && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
	{
		app->clear_x1 = gx;
		app->clear_y1 = gy;
	}
	if (app->clear_select_drag && IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
		clear_select_apply(app);
}
