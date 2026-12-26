/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   browser_preview.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:29:54 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 18:33:33 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	draw_list_row_folder(t_list_ctx ctx, int ri, Rectangle row,
			const char *slash)
{
	char	folder[32];
	int		fl;
	int		tw;

	folder[0] = 0;
	if (slash)
	{
		fl = (int)(slash - ctx.names[ri]);
		if (fl < 31)
		{
			memcpy(folder, ctx.names[ri], fl);
			folder[fl] = 0;
		}
	}
	if (folder[0])
	{
		tw = MeasureText(folder, FS - 3);
		DrawText(folder, (int)row.x + row.width - tw - 8,
			(int)row.y + 9, FS - 3, ui_c_dim());
	}
}

static void	draw_list_row_label(t_list_ctx ctx, int ri, Rectangle row, bool hov)
{
	const char	*slash;
	const char	*dname;

	slash = strrchr(ctx.names[ri], '/');
	if (slash)
		dname = slash + 1;
	else
		dname = ctx.names[ri];
	if (hov)
		DrawText(dname, (int)row.x + 14, (int)row.y + 7, FS, ui_c_hi());
	else
		DrawText(dname, (int)row.x + 14, (int)row.y + 7, FS, ui_c_text());
	draw_list_row_folder(ctx, ri, row, slash);
}

static void	draw_list_row_bg(Rectangle row, bool hov)
{
	if (hov)
		DrawRectangleRec(row, ui_c_hover());
	else
		DrawRectangleRec(row, ui_c_panel2());
	if (hov)
		DrawRectangleLinesEx(row, 1.0f, ui_c_hi());
	else
		DrawRectangleLinesEx(row, 1.0f, ui_c_border());
}

bool	load_preview_cache(const char *path, t_chunk_map *cached_map)
{
	if (load_rle(path, cached_map, 0, 0) != 0)
	{
		map_free(cached_map);
		return (false);
	}
	if (cached_map->chunk_count == 0)
	{
		map_free(cached_map);
		return (false);
	}
	return (true);
}

t_prev_scale	compute_preview_scale(t_bbox box, Rectangle dest)
{
	t_prev_scale	s;
	float			scx;
	float			scy;

	scx = (dest.width - 8.0f) / (float)(box.x1 - box.x0 + 1);
	scy = (dest.height - 8.0f) / (float)(box.y1 - box.y0 + 1);
	if (scx < scy)
		s.scale = scx;
	else
		s.scale = scy;
	if (s.scale < 0.1f)
		s.scale = 0.1f;
	s.ox = dest.x + 4
		+ ((dest.width - 8) - (box.x1 - box.x0 + 1) * s.scale) * 0.5f;
	s.oy = dest.y + 4
		+ ((dest.height - 8) - (box.y1 - box.y0 + 1) * s.scale) * 0.5f;
	if (s.scale < 1.0f)
		s.cw = 1.0f;
	else
		s.cw = s.scale;
	return (s);
}
