/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_cells.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 14:11:57 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 22:41:31 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	handle_drawing_start(t_app *app, int gx, int gy)
{
	bool	lb;
	bool	rb;

	lb = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
	rb = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
	if (!(lb || rb) || app->drawing)
		return ;
	push_undo(app);
	app->drawing = true;
	if (lb)
		app->draw_val = 1;
	else
		app->draw_val = 0;
	app->last_gx = gx;
	app->last_gy = gy;
	set_cell_global(&app->map, gx, gy, app->draw_val);
}

static void	handle_drawing_move(t_app *app, int gx, int gy)
{
	bool	lb;
	bool	rb;

	lb = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
	rb = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
	if (!app->drawing || !(lb || rb))
		return ;
	draw_line_cells(&app->map,
		(t_rect){app->last_gx, app->last_gy, gx, gy}, app->draw_val);
	app->last_gx = gx;
	app->last_gy = gy;
}

static void	bresenham_step(int *x0, int *y0, t_bresenham *b)
{
	int	e2;

	e2 = 2 * b->err;
	if (e2 >= b->dy)
	{
		b->err += b->dy;
		*x0 += b->sx;
	}
	if (e2 <= b->dx)
	{
		b->err += b->dx;
		*y0 += b->sy;
	}
}

static void	draw_line_cells(t_chunk_map *map, t_rect r, int val)
{
	t_bresenham	b;
	int			x0;
	int			y0;

	x0 = r.xa;
	y0 = r.ya;
	b.dx = abs(r.xb - x0);
	b.sx = bresenham_sx(x0, r.xb);
	b.dy = -abs(r.yb - y0);
	b.sy = bresenham_sy(y0, r.yb);
	b.err = b.dx + b.dy;
	while (1)
	{
		set_cell_global(map, x0, y0, val);
		if (x0 == r.xb && y0 == r.yb)
			break ;
		bresenham_step(&x0, &y0, &b);
	}
}

void	handle_drawing(t_app *app, Vector2 mouse, bool on_ui)
{
	int	gx;
	int	gy;

	if (on_ui || app->clear_select_mode || app->copy_select_mode
		|| app->paste_mode || app->mid_panning)
		return ;
	gx = (int)floorf((mouse.x - app->cam.offset.x) / app->cam.zoom);
	gy = (int)floorf((mouse.y - app->cam.offset.y) / app->cam.zoom);
	handle_drawing_start(app, gx, gy);
	handle_drawing_move(app, gx, gy);
}
