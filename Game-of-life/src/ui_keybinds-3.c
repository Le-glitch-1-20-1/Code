/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_keybinds-3.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 23:04:34 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/24 22:55:43 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ui.h"

int	kb_draw_list(t_kb_view v, int scroll_px, int wait_idx,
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

void	kb_draw_scrollbar(t_kb_view v, int list_h, int total_h, int scroll_px)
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

int	kb_row_click(t_kb_view v, t_kb_row r, t_key_config *cfg)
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

int	kb_draw_list_step(t_kb_view v, t_kb_row r, t_key_config *cfg)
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

int	kb_total_h(void)
{
	const t_kb_entry	*e;
	int					total_h;
	int					k;

	total_h = 0;
	k = 0;
	while (k < KB_N)
	{
		e = kb_table_at(k);
		if (!e)
			break ;
		if (e->label)
			total_h += 30;
		else
			total_h += 28;
		k++;
	}
	return (total_h);
}
