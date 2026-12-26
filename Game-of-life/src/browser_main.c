/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   browser_main.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:36:32 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 18:38:31 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static bool	browser_step(t_browser_view v, char *out_path, int path_len,
	t_browser_state *bs)
{
	static char	names[MAX_RLE][128];
	static int	count = -1;

	draw_browser_header(v);
	if (count < 0)
	{
		browser_load_files(names, &count);
		bs->scroll = 0;
	}
	if (browser_draw_content(v, names,
			(t_search_state){bs->search, &bs->search_edit, &bs->scroll},
		(t_browser_ctx){&count, out_path, path_len}))
		return (true);
	return (browser_finish(v, &count,
			(t_search_state){bs->search, &bs->search_edit, &bs->scroll}));
}

static bool	draw_list_rows(t_list_ctx ctx, t_list_geom g)
{
	bool	chosen;
	int		i;

	chosen = false;
	*ctx.hovered_idx = -1;
	i = *ctx.scroll;
	while (i < *ctx.scroll + g.vis && i < ctx.fcount)
	{
		if (draw_list_row(ctx, g, i))
			chosen = true;
		i++;
	}
	return (chosen);
}

static void	draw_rle_preview_valid(t_chunk_map *map, Rectangle dest)
{
	t_bbox	box;

	map_bounding_box(map, &box);
	if (box.x1 - box.x0 + 1 <= 0 || box.y1 - box.y0 + 1 <= 0)
		return ;
	DrawRectangleRec(dest, (Color){10, 10, 15, 255});
	DrawRectangleLinesEx(dest, 1.0f, ui_c_border());
	draw_rle_preview_cells(map, dest, box);
}

bool	ui_draw_load_browser(char *out_path, int path_len, bool *cancelled)
{
	static t_browser_state	bs;
	t_browser_view			v;

	if (cancelled)
		*cancelled = false;
	overlay();
	v = browser_layout();
	if (browser_step(v, out_path, path_len, &bs))
		return (true);
	if (cancelled)
		*cancelled = true;
	return (false);
}

bool	browser_draw_list(t_list_ctx ctx)
{
	static t_list_geom	g;
	Rectangle			thumb;
	bool				chosen;
	Rectangle			wheel_zone;

	g.list_w = (int)ctx.p.width - 520 - 8;
	g.rh = 32;
	g.vis = (ctx.list_bot - ctx.list_top) / g.rh;
	g.lx = (int)ctx.p.x + 16;
	g.sb_x = g.lx + g.list_w - 5;
	g.track_h = (float)(ctx.list_bot - ctx.list_top);
	thumb = handle_scrollbar_drag(&g, ctx);
	wheel_zone = (Rectangle){ctx.p.x, ctx.p.y + 82,
		(float)(g.list_w + 20), (float)((int)ctx.p.height - 132)};
	if (CheckCollisionPointRec(GetMousePosition(), wheel_zone))
		*ctx.scroll -= (int)GetMouseWheelMove();
	chosen = draw_list_rows(ctx, g);
	draw_list_scrollbar_thumb(g, ctx, thumb);
	return (chosen);
}
