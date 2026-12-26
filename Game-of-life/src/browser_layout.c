/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   browser_layout.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:26:10 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 18:29:38 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	reset_browser_state(int *count, int *scroll, char *search,
			bool *search_edit)
{
	*count = -1;
	*scroll = 0;
	search[0] = 0;
	*search_edit = false;
}

static void	draw_browser_header(t_browser_view v)
{
	panel_draw(v.p, ui_c_panel(), ui_c_hi());
	text_c("LOAD PATTERN", FL, (Vector2){v.p.x + v.pw / 2,
		v.p.y + 26}, ui_c_hi());
	DrawLine((int)v.p.x + 10, (int)v.p.y + 48,
		(int)v.p.x + v.pw - 10, (int)v.p.y + 48, ui_c_border());
}

static t_browser_view	browser_layout(void)
{
	t_browser_view	v;
	int				sw;
	int				sh;

	sw = GetScreenWidth();
	sh = GetScreenHeight();
	v.pw = 970;
	if (sh - 80 < 580)
		v.ph = sh - 80;
	else
		v.ph = 580;
	v.p = (Rectangle){(sw - v.pw) / 2.0f, (sh - v.ph) / 2.0f,
		(float)v.pw, (float)v.ph};
	v.list_top = (int)v.p.y + 82;
	v.list_bot = (int)v.p.y + v.ph - 50;
	return (v);
}

static void	draw_preview_node(const t_chunk *node, t_bbox box, t_prev_scale s)
{
	int	ly;
	int	lx;
	int	gx;
	int	gy;

	ly = 0;
	while (ly < CHUNK_SIZE)
	{
		if (node->cells[ly])
		{
			lx = 0;
			while (lx < CHUNK_SIZE)
			{
				if (chunk_get(node, lx, ly))
				{
					gx = node->cx * CHUNK_SIZE + lx - box.x0;
					gy = node->cy * CHUNK_SIZE + ly - box.y0;
					DrawRectangleRec((Rectangle){s.ox + gx * s.scale,
						s.oy + gy * s.scale, s.cw, s.cw}, ui_c_hi());
				}
				lx++;
			}
		}
		ly++;
	}
}

void	draw_rle_preview_cells(t_chunk_map *map, Rectangle dest, t_bbox box)
{
	t_chunk			*node;
	int				bi;
	t_prev_scale	s;

	s = compute_preview_scale(box, dest);
	BeginScissorMode((int)dest.x, (int)dest.y,
		(int)dest.width, (int)dest.height);
	bi = 0;
	node = map_first(map, &bi);
	while (node)
	{
		draw_preview_node(node, box, s);
		node = map_next(map, &bi, node);
	}
	EndScissorMode();
}
