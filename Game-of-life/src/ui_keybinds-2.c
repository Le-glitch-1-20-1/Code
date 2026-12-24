/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_keybinds-2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 23:05:50 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/24 22:55:55 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ui.h"

void	kb_draw_sep(t_kb_view v, int cy, const t_kb_entry *e, int rh_sep)
{
	int	sy;

	if (!e)
		return ;
	sy = cy + 3;
	DrawRectangle(v.list_x, sy, v.list_w - 10, rh_sep - 6,
		(Color){35, 35, 55, 255});
	DrawRectangleLinesEx((Rectangle){(float)v.list_x, (float)sy,
		(float)(v.list_w - 10), (float)(rh_sep - 6)}, 1.0f, ui_c_border());
	DrawRectangle(v.list_x, sy, 3, rh_sep - 6, ui_c_hi());
	DrawText(e->label_cat, v.list_x + 12,
		sy + (rh_sep - 6 - FS) / 2, FS, ui_c_hi());
}

void	kb_draw_key_badge(t_kb_view v, t_kb_row r, t_key_config *cfg,
			int rh_key)
{
	const t_kb_entry	*e;
	const char			*kn;
	int					kw;
	Rectangle			kb;

	e = kb_table_at(r.i);
	if (!e || e->offset < 0)
		return ;
	kn = kname(*kb_field(cfg, e->offset));
	if (r.wait_idx == r.i)
		kn = "[ ... ]";
	kw = MeasureText(kn, FS) + 18;
	if (kw < 76)
		kw = 76;
	kb = (Rectangle){(float)(v.list_x + v.list_w - 14 - kw),
		(float)(r.cy + 3), (float)kw, (float)(rh_key - 8)};
	DrawRectangleRec(kb, (r.wait_idx == r.i) ? ui_c_hi() : ui_c_hover());
	DrawRectangleLinesEx(kb, 1.0f, ui_c_hi());
	text_c(kn, FS, (Vector2){kb.x + kb.width / 2.0f,
		kb.y + kb.height / 2.0f},
		(r.wait_idx == r.i) ? ui_c_bg() : ui_c_hi());
}

void	kb_draw_ctrl_badge(t_kb_view v, t_kb_row r,
			t_key_config *cfg, int rh_key)
{
	const t_kb_entry	*e;
	Rectangle			box;
	const char			*mod_label;
	int					bw;
	int					key_col_x;

	e = kb_table_at(r.i);
	if (!e || !keybind_uses_ctrl_offset(e->offset))
		return ;
	if (e->offset == (int)offsetof(t_key_config, mod_save))
		return ;
	mod_label = kname(cfg->mod_save);
	bw = MeasureText(mod_label, 13) + 16;
	key_col_x = v.list_x + v.list_w - 14 - 84;
	box = (Rectangle){(float)(key_col_x - bw - 6), (float)(r.cy + 4),
		(float)bw, (float)(rh_key - 10)};
	DrawRectangleRec(box, (Color){52, 42, 88, 255});
	DrawRectangleLinesEx(box, 1.0f, ui_c_hi());
	text_c(mod_label, 13, (Vector2){box.x + box.width / 2.0f,
		box.y + box.height / 2.0f}, ui_c_hi());
}

void	kb_draw_row(t_kb_view v, t_kb_row r, t_key_config *cfg)
{
	const t_kb_entry	*e;
	Rectangle			row;
	Color				bg;
	Color				fg;
	int					dup_x;

	e = kb_table_at(r.i);
	if (!e)
		return ;
	row = (Rectangle){(float)v.list_x, (float)r.cy,
		(float)(v.list_w - 10), 28.0f};
	bg = (r.wait_idx == r.i) ? ui_c_active() : (Color){22, 22, 36, 220};
	fg = (r.wait_idx == r.i) ? ui_c_hi() : ui_c_text();
	DrawRectangleRec(row, bg);
	DrawRectangleLinesEx(row, 1.0f, (Color){40, 40, 60, 255});
	DrawText(e->label, v.list_x + 12, r.cy + (28 - FS) / 2, FS, fg);
	kb_draw_ctrl_badge(v, r, cfg, 30);
	kb_draw_key_badge(v, r, cfg, 30);
	if (keybind_find_conflict(cfg, r.i) >= 0)
	{
		dup_x = v.list_x + v.list_w - 295;
		if (dup_x < v.list_x + 190)
			dup_x = v.list_x + 190;
		DrawRectangleLinesEx(row, 1.5f, ui_c_red());
		DrawText("DUPLICATE", dup_x, r.cy + 7, 12, ui_c_red());
	}
}
