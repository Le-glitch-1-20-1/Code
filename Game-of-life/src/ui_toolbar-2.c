/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_toolbar-2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 07:04:52 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 19:57:33 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static t_ui_action	toolbar_view_theme(int *x, t_toolbar_geom g, int theme_idx,
				t_ui_action act)
{
	t_color_theme	ti;
	Rectangle		tr;
	bool			thov;
	char			tt[48];

	if (theme_idx >= 0 && theme_idx < 5)
		ti = get_theme(theme_idx);
	else
		ti = get_theme(0);
	tr = (Rectangle){(float)*x, (float)g.pad, (float)g.bsz, (float)g.bsz};
	thov = CheckCollisionPointRec(GetMousePosition(), tr);
	theme_btn_draw(tr, ti, thov, tt);
	*x += g.bsz + g.pad;
	if (act == UI_ACTION_NONE && thov
		&& IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
		return (UI_ACTION_NEXT_THEME);
	return (act);
}

static t_ui_action	toolbar_tools_btns(int *x, int pad, int bsz)
{
	t_ui_action		act;
	t_toolbar_geom	g;

	g = (t_toolbar_geom){pad, bsz};
	act = UI_ACTION_NONE;
	if (toolbar_btn(x, g, icon_copy, "Copy zone"))
		act = UI_ACTION_COPY_ZONE;
	if (act == UI_ACTION_NONE && toolbar_btn(x, g, icon_paste, "Paste"))
		act = UI_ACTION_PASTE;
	if (act == UI_ACTION_NONE && toolbar_btn(x, g, icon_clear_zone,
			"Clear zone"))
		act = UI_ACTION_CLEAR_ZONE;
	return (act);
}

static t_ui_action	toolbar_tools(int *x, int pad, int bsz)
{
	t_ui_action		act;
	t_toolbar_geom	g;

	g = (t_toolbar_geom){pad, bsz};
	act = UI_ACTION_NONE;
	DrawLine(*x + 3, pad + 2, *x + 3, pad + bsz - 2, ui_c_border());
	*x += 12;
	if (toolbar_btn(x, g, icon_random, "Random"))
		act = UI_ACTION_RANDOM;
	if (act == UI_ACTION_NONE)
		act = toolbar_tools_btns(x, pad, bsz);
	return (act);
}

t_ui_action	toolbar_view(int *x, int pad, int bsz, int theme_idx)
{
	t_ui_action		act;
	t_toolbar_geom	g;

	g = (t_toolbar_geom){pad, bsz};
	act = toolbar_center_btn(x, pad, bsz);
	DrawLine(*x + 3, pad + 2, *x + 3, pad + bsz - 2, ui_c_border());
	*x += 12;
	if (act == UI_ACTION_NONE && toolbar_btn(x, g, icon_grid, "Grid"))
		act = UI_ACTION_TOGGLE_GRID;
	if (act == UI_ACTION_NONE && toolbar_btn(x, g, icon_hud, "HUD"))
		act = UI_ACTION_TOGGLE_HUD;
	if (act == UI_ACTION_NONE && toolbar_btn(x, g, icon_chunk_debug,
			"Chunk debug"))
		act = UI_ACTION_TOGGLE_CHUNK_DEBUG;
	act = toolbar_view_theme(x, g, theme_idx, act);
	return (act);
}

void	toolbar_center_crosshair(Rectangle rb, bool hov2)
{
	float	r2;
	float	cx2;
	float	cy2;
	Color	col;

	r2 = rb.width * 0.35f * 0.8f;
	cx2 = rb.x + rb.width / 2;
	cy2 = rb.y + rb.height / 2;
	if (hov2)
		col = ui_c_hi();
	else
		col = ui_c_text();
	DrawLineEx((Vector2){cx2 - r2, cy2}, (Vector2){cx2 + r2, cy2}, 1.5f, col);
	DrawLineEx((Vector2){cx2, cy2 - r2}, (Vector2){cx2, cy2 + r2}, 1.5f, col);
	DrawCircleLines((int)cx2, (int)cy2, (int)(r2 * 0.6f), col);
	if (hov2)
		draw_tooltip(rb, "Center");
}
