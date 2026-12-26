/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   select_copy.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 16:42:13 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 23:03:32 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	copy_select_fill(t_app *app, t_rect r)
{
	int	x;
	int	y;

	map_free(&app->clipboard);
	map_init(&app->clipboard);
	y = r.ya;
	while (y <= r.yb)
	{
		x = r.xa;
		while (x <= r.xb)
		{
			if (get_cell_global(&app->map, x, y))
				set_cell_global(&app->clipboard, x - r.xa, y - r.ya, 1);
			x++;
		}
		y++;
	}
	app->clipboard_valid = true;
	app->copy_select_mode = false;
	app->copy_select_drag = false;
}

static void	copy_select_apply(t_app *app)
{
	t_rect	r;

	get_copy_bounds(app, &r);
	copy_select_fill(app, r);
}

void	minmax_copy(t_app *app, t_rect *out)
{
	if (app->copy_x0 < app->copy_x1)
		out->xa = app->copy_x0;
	else
		out->xa = app->copy_x1;
	if (app->copy_y0 < app->copy_y1)
		out->ya = app->copy_y0;
	else
		out->ya = app->copy_y1;
	if (app->copy_x0 > app->copy_x1)
		out->xb = app->copy_x0;
	else
		out->xb = app->copy_x1;
	if (app->copy_y0 > app->copy_y1)
		out->yb = app->copy_y0;
	else
		out->yb = app->copy_y1;
}

static void	get_copy_bounds(t_app *app, t_rect *out)
{
	minmax_copy(app, out);
}

void	handle_copy_select(t_app *app, Vector2 mouse, bool on_ui)
{
	int	gx;
	int	gy;

	if (!app->copy_select_mode || on_ui || app->mid_panning)
		return ;
	gx = (int)floorf((mouse.x - app->cam.offset.x) / app->cam.zoom);
	gy = (int)floorf((mouse.y - app->cam.offset.y) / app->cam.zoom);
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
	{
		app->copy_select_drag = true;
		app->copy_x0 = gx;
		app->copy_y0 = gy;
		app->copy_x1 = gx;
		app->copy_y1 = gy;
	}
	if (app->copy_select_drag && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
	{
		app->copy_x1 = gx;
		app->copy_y1 = gy;
	}
	if (app->copy_select_drag && IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
		copy_select_apply(app);
}
