/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   browser_rows.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:33:59 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 18:36:03 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static bool	draw_list_row(t_list_ctx ctx, t_list_geom g, int i)
{
	Rectangle	row;
	bool		hov;
	int			ri;

	ri = ctx.filtered[i];
	row = (Rectangle){(float)g.lx - 6,
		(float)(ctx.list_top + (i - *ctx.scroll) * g.rh),
		(float)g.list_w, (float)(g.rh - 2)};
	hov = CheckCollisionPointRec(GetMousePosition(), row);
	if (hov)
		*ctx.hovered_idx = ri;
	draw_list_row_bg(row, hov);
	draw_list_row_label(ctx, ri, row, hov);
	if (hov && IsMouseButtonReleased(0))
	{
		snprintf(ctx.out_path, ctx.path_len, "%s", ctx.names[ri]);
		return (true);
	}
	return (false);
}

static void	preview_no_hover_msg(Rectangle pr, int lh)
{
	text_c("Hover a", FS - 2, (Vector2){pr.x + pr.width / 2,
		pr.y + lh / 2 - 10}, ui_c_dim());
	text_c("file to", FS - 2, (Vector2){pr.x + pr.width / 2,
		pr.y + lh / 2 + 8}, ui_c_dim());
	text_c("preview", FS - 2, (Vector2){pr.x + pr.width / 2,
		pr.y + lh / 2 + 26}, ui_c_dim());
}

static void	browser_draw_preview(t_browser_view v, char names[MAX_RLE][128],
			int hovered_idx)
{
	Rectangle	pr;
	Rectangle	pdest;
	int			prx;
	int			lh;

	prx = (int)v.p.x + 16 + (v.pw - 530) + 8;
	lh = v.list_bot - v.list_top;
	pr = (Rectangle){(float)prx, (float)v.list_top, (float)(500 - 8),
		(float)lh};
	panel_draw(pr, (Color){10, 10, 15, 255}, ui_c_border());
	text_c("Preview", FS - 1, (Vector2){pr.x + pr.width / 2, pr.y + 12},
		ui_c_dim());
	if (hovered_idx >= 0)
	{
		pdest = (Rectangle){pr.x + 6, pr.y + 24, pr.width - 12,
			(float)lh - 36};
		draw_rle_preview(names[hovered_idx], pdest);
	}
	else
		preview_no_hover_msg(pr, lh);
}

static bool	browser_finish(t_browser_view v, int *count,
				t_search_state st)
{
	if (ui_button((Rectangle){v.p.x + v.pw / 2 - 65, v.p.y + v.ph - 42,
			130, 32}, "Cancel", false) == BTN_CLICKED
		|| IsKeyPressed(KEY_ESCAPE))
	{
		reset_browser_state(count, st.scroll, st.search, st.search_edit);
		return (true);
	}
	return (false);
}

bool	browser_draw_content(t_browser_view v, char names[MAX_RLE][128],
				t_search_state st, t_browser_ctx bc)
{
	int		filtered[MAX_RLE];
	int		fcount;
	int		hovered_idx;
	bool	chosen;

	hovered_idx = -1;
	browser_draw_search(v.p, v.pw, st);
	fcount = browser_filter(names, *bc.count, filtered, st.search);
	chosen = browser_draw_list((t_list_ctx){names, filtered, fcount, v.p,
			v.list_top, v.list_bot, st.scroll, &hovered_idx, bc.out_path,
			bc.path_len});
	draw_no_results(v, fcount, *bc.count);
	browser_draw_preview(v, names, hovered_idx);
	if (chosen)
	{
		reset_browser_state(bc.count, st.scroll, st.search, st.search_edit);
		return (true);
	}
	return (false);
}
