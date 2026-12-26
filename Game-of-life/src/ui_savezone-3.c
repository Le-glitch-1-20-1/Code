/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_savezone-3.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 23:06:43 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 23:03:47 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static bool	sz_phase1_save(t_save_zone_state *sz, char *out_path, int path_len,
		bool *editing)
{
	const char	*nm;

	if (sz->name_buf[0])
		nm = sz->name_buf;
	else
		nm = "my_pattern";
	snprintf(out_path, path_len, "assets/%s.rle", nm);
	*editing = false;
	return (true);
}

static void	sz_draw_info_box(t_bbox box)
{
	char	info1[80];
	char	info2[80];

	snprintf(info1, sizeof(info1), "RLE Export: %d x %d",
		box.x1 - box.x0 + 1, box.y1 - box.y0 + 1);
	snprintf(info2, sizeof(info2), "Cells: %d",
		(box.x1 - box.x0 + 1) * (box.y1 - box.y0 + 1));
	DrawRectangle(10, 50, 240, 50, (Color){14, 14, 22, 210});
	DrawRectangleLinesEx((Rectangle){10, 50, 240, 50}, 1.5f,
		(Color){127, 119, 221, 180});
	DrawText(info1, 18, 58, 15, (Color){200, 200, 255, 240});
	DrawText(info2, 18, 78, 15, (Color){200, 200, 255, 240});
}

static void	sz_draw_dragging(t_save_zone_state *sz, t_camera2d_gol cam)
{
	t_bbox		box;
	Rectangle	r;

	box = sz_normalize_box(sz);
	r.x = box.x0 * cam.zoom + cam.offset.x;
	r.y = box.y0 * cam.zoom + cam.offset.y;
	r.width = (box.x1 - box.x0 + 1) * cam.zoom;
	r.height = (box.y1 - box.y0 + 1) * cam.zoom;
	DrawRectangle((int)r.x, (int)r.y, (int)r.width, (int)r.height,
		(Color){221, 185, 60, 30});
	DrawRectangleLinesEx(r, 2.0f, (Color){221, 185, 60, 220});
	sz_draw_info_box(box);
}

static bool	sz_phase1(t_save_zone_state *sz, char *out_path, int path_len)
{
	static bool	editing = false;
	Rectangle	p;
	int			pw;
	int			ph;

	pw = 480;
	ph = 230;
	overlay();
	p = (Rectangle){(GetScreenWidth() - pw) / 2.0f,
		(GetScreenHeight() - ph) / 2.0f, pw, ph};
	panel_draw(p, ui_c_panel(), ui_c_hi());
	sz_draw_info(sz, p, pw);
	sz_draw_namefield(sz, p, pw, &editing);
	if (ui_button((Rectangle){p.x + 24, p.y + ph - 46, 160, 34},
		"Save", false) == BTN_CLICKED
		|| (editing && IsKeyPressed(KEY_ENTER)))
		return (sz_phase1_save(sz, out_path, path_len, &editing));
	if (ui_button((Rectangle){p.x + pw - 184, p.y + ph - 46, 160, 34},
		"Cancel", false) == BTN_CLICKED || IsKeyPressed(KEY_ESCAPE))
	{
		editing = false;
		sz->cancelled = true;
	}
	return (false);
}

bool	ui_draw_save_zone(t_save_zone_state *sz, t_camera2d_gol cam,
		char *out_path, int path_len)
{
	if (sz->phase == 0)
	{
		sz_phase0_input(sz, cam);
		sz_phase0_draw(sz, cam);
		if (IsKeyPressed(KEY_ESCAPE))
			sz->cancelled = true;
		return (false);
	}
	return (sz_phase1(sz, out_path, path_len));
}
