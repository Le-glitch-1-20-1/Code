/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kb_draw-2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:54:22 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 22:57:52 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	kb_draw_row(t_kb_view v, t_kb_row r, t_key_config *cfg)
{
	const t_kb_entry	*e;
	Rectangle			row;
	Color				bg;
	Color				fg;

	e = kb_table_at(r.i);
	if (!e)
		return ;
	row = (Rectangle){(float)v.list_x, (float)r.cy,
		(float)(v.list_w - 10), 28.0f};
	bg = (Color){22, 22, 36, 220};
	fg = ui_c_text();
	if (r.wait_idx == r.i)
	{
		bg = ui_c_active();
		fg = ui_c_hi();
	}
	DrawRectangleRec(row, bg);
	DrawRectangleLinesEx(row, 1.0f, (Color){40, 40, 60, 255});
	DrawText(e->label, v.list_x + 12, r.cy + (28 - FS) / 2, FS, fg);
	kb_draw_ctrl_badge(v, r, cfg, 30);
	kb_draw_key_badge(v, r, cfg, 30);
	if (keybind_find_conflict(cfg, r.i) >= 0)
		kb_draw_row_conflict(v, r, row);
}

static int	kb_draw_list(t_kb_view v, int scroll_px, int wait_idx,
			t_key_config *cfg)
{
	const t_kb_entry	*e;
	int					cy;
	int					i;

	cy = v.list_top - scroll_px;
	i = 0;
	while (i < KB_N)
	{
		e = kb_table_at(i);
		if (!e)
			break ;
		wait_idx = kb_draw_list_step(v, (t_kb_row){cy, i, wait_idx}, cfg);
		if (!e->label)
			cy += 28;
		else
			cy += 30;
		i++;
	}
	return (wait_idx);
}

static int	kb_draw_list_step(t_kb_view v, t_kb_row r, t_key_config *cfg)
{
	const t_kb_entry	*e;

	e = kb_table_at(r.i);
	if (!e)
		return (r.wait_idx);
	if (!e->label)
	{
		if (r.cy + 28 > v.list_top && r.cy < v.list_bot)
			kb_draw_sep(v, r.cy, e, 28);
	}
	else if (r.cy + 30 > v.list_top && r.cy < v.list_bot)
	{
		kb_draw_row(v, r, cfg);
		r.wait_idx = kb_row_click(v, r, cfg);
	}
	return (r.wait_idx);
}

static void	kb_draw_scrollbar(t_kb_view v, int list_h, int total_h, int scroll_px)
{
	float	ratio;
	float	bar_h;
	int		ms;
	float	bar_y;

	if (total_h <= list_h || list_h <= 0)
		return ;
	ratio = (float)list_h / total_h;
	bar_h = list_h * ratio;
	if (bar_h < 24.0f)
		bar_h = 24.0f;
	ms = total_h - list_h;
	bar_y = v.list_top + (list_h - bar_h) * scroll_px / ms;
	DrawRectangle(v.list_x + v.list_w - 6, v.list_top, 6, list_h,
		(Color){30, 30, 48, 220});
	DrawRectangle(v.list_x + v.list_w - 6, (int)bar_y, 6, (int)bar_h,
		ui_c_hi());
}

static int	kb_row_click(t_kb_view v, t_kb_row r, t_key_config *cfg)
{
	const t_kb_entry	*e;
	const char			*kn;
	int					kw;
	Rectangle			hit;
	Vector2				m;

	e = kb_table_at(r.i);
	if (!e || e->offset < 0 || r.wait_idx >= 0)
		return (r.wait_idx);
	if (r.cy < v.list_top || r.cy + 28 > v.list_bot)
		return (r.wait_idx);
	kn = kname(*kb_field(cfg, e->offset));
	kw = MeasureText(kn, FS) + 18;
	if (kw < 76)
		kw = 76;
	hit = (Rectangle){(float)(v.list_x + v.list_w - 14 - kw),
		(float)(r.cy + 3), (float)kw, 22.0f};
	m = GetMousePosition();
	if (CheckCollisionPointRec(m, hit)
		&& IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
		return (r.i);
	return (r.wait_idx);
}
