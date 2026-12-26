/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   overlay_stamp.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:36:42 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:38:38 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	stamp_chunk(t_app *app, const t_chunk *c, int ox, int oy)
{
	int	lx;
	int	ly;

	ly = 0;
	while (ly < CHUNK_SIZE)
	{
		if (c->cells[ly])
		{
			lx = 0;
			while (lx < CHUNK_SIZE)
			{
				if (chunk_get(c, lx, ly))
					set_cell_global(&app->map,
						c->cx * CHUNK_SIZE + lx + ox,
						c->cy * CHUNK_SIZE + ly + oy, 1);
				lx++;
			}
		}
		ly++;
	}
}

static void	draw_preview_chunk(t_app *app, const t_chunk *c, t_chunk_draw d)
{
	int	lx;
	int	ly;

	ly = 0;
	while (ly < CHUNK_SIZE)
	{
		if (c->cells[ly])
		{
			lx = 0;
			while (lx < CHUNK_SIZE)
			{
				if (chunk_get(c, lx, ly))
					DrawRectangleRec((Rectangle){
						(c->cx * CHUNK_SIZE + lx + d.gx)
						* app->cam.zoom + app->cam.offset.x,
						(c->cy * CHUNK_SIZE + ly + d.gy)
						* app->cam.zoom + app->cam.offset.y,
						d.cs, d.cs}, (Color){221, 185, 60, 160});
				lx++;
			}
		}
		ly++;
	}
}

static void	draw_place_preview_rect(t_app *app, t_prev_rect r)
{
	float	sx;
	float	sy;
	float	rw;
	float	rh;

	sx = (r.x0 + r.gx) * app->cam.zoom + app->cam.offset.x;
	sy = (r.y0 + r.gy) * app->cam.zoom + app->cam.offset.y;
	rw = (r.x1 - r.x0 + 1) * app->cam.zoom;
	rh = (r.y1 - r.y0 + 1) * app->cam.zoom;
	DrawRectangle((int)sx, (int)sy, (int)rw, (int)rh,
		(Color){221, 185, 60, 40});
	DrawRectangleLinesEx((Rectangle){sx, sy, rw, rh}, 2.0f,
		(Color){221, 185, 60, 200});
}

void	stamp_pattern(t_app *app, int ox, int oy)
{
	t_chunk	*n;
	int		bi;

	bi = 0;
	n = map_first(&app->place_map, &bi);
	while (n)
	{
		stamp_chunk(app, n, ox, oy);
		n = map_next(&app->place_map, &bi, n);
	}
}

void	draw_place_preview_cells(t_app *app, int gx, int gy, float cs)
{
	t_chunk	*n;
	int		bi;

	bi = 0;
	n = map_first(&app->place_map, &bi);
	while (n)
	{
		draw_preview_chunk(app, n, (t_chunk_draw){gx, gy, cs});
		n = map_next(&app->place_map, &bi, n);
	}
}
