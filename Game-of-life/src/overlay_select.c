/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   overlay_select.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:39:37 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 22:36:54 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static int	count_cells_in_rect(t_app *app, t_rect r)
{
	int	count;
	int	x;
	int	y;

	count = 0;
	y = r.ya;
	while (y <= r.yb)
	{
		x = r.xa;
		while (x <= r.xb)
		{
			if (get_cell_global(&app->map, x, y))
				count++;
			x++;
		}
		y++;
	}
	return (count);
}

static void	draw_selections_copy(t_app *app)
{
	t_rect	r;

	if (!app->copy_select_mode)
		return ;
	if (!app->copy_select_drag)
	{
		draw_selection_info_box((t_sel_box){"Copy", 0, 0, -1, -1, 0});
		return ;
	}
	minmax_copy(app, &r);
	draw_select_overlay(app, r, (t_overlay_style){"Copy",
		(Color){50, 120, 220, 45}, (Color){80, 160, 255, 230}});
}

static void	draw_select_overlay(t_app *app, t_rect r, t_overlay_style style)
{
	float	sx;
	float	sy;
	float	rw;
	float	rh;
	int		count;

	sx = r.xa * app->cam.zoom + app->cam.offset.x;
	sy = r.ya * app->cam.zoom + app->cam.offset.y;
	rw = (r.xb - r.xa + 1) * app->cam.zoom;
	rh = (r.yb - r.ya + 1) * app->cam.zoom;
	DrawRectangleRec((Rectangle){sx, sy, rw, rh}, style.fill);
	DrawRectangleLinesEx((Rectangle){sx, sy, rw, rh}, 2.0f, style.border);
	count = count_cells_in_rect(app, r);
	draw_selection_info_box((t_sel_box){style.title, r.xa, r.ya,
		r.xb, r.yb, count});
}

void	draw_selection_info_box(t_sel_box b)
{
	char	info1[80];
	char	info2[80];
	int		pw;
	int		ph;

	if (b.x1 >= b.x0)
		pw = abs(b.x1 - b.x0) + 1;
	else
		pw = 0;
	if (b.y1 >= b.y0)
		ph = abs(b.y1 - b.y0) + 1;
	else
		ph = 0;
	snprintf(info1, sizeof(info1), "%s : %d x %d", b.title, pw, ph);
	snprintf(info2, sizeof(info2), "Cells : %d", b.alive);
	DrawRectangle(10, 50, 240, 50, (Color){14, 14, 22, 210});
	DrawRectangleLinesEx((Rectangle){10, 50, 240, 50}, 1.5f,
		(Color){127, 119, 221, 180});
	DrawText(info1, 18, 58, 15, (Color){200, 200, 255, 240});
	DrawText(info2, 18, 78, 15, (Color){200, 200, 255, 240});
}

void	draw_selections_clear(t_app *app)
{
	t_rect	r;

	if (!app->clear_select_mode)
		return ;
	if (!app->clear_select_drag)
	{
		draw_selection_info_box((t_sel_box){"Clear", 0, 0, -1, -1, 0});
		return ;
	}
	minmax_clear(app, &r);
	draw_select_overlay(app, r, (t_overlay_style){"Clear",
		(Color){220, 50, 50, 55}, (Color){255, 80, 80, 230}});
}
