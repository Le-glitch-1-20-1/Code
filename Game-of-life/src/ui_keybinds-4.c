/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_keybinds-4.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 23:04:34 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/24 22:55:32 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ui.h"

void	kb_draw_header(Rectangle p)
{
	panel_draw(p, ui_c_panel(), ui_c_hi());
	DrawText("KEYBIND SETTINGS", (int)p.x + 18, (int)p.y + 15, FM, ui_c_hi());
	DrawLine((int)p.x + 10, (int)p.y + 44, (int)p.x + (int)p.width - 10,
		(int)p.y + 44, ui_c_border());
}

bool	kb_close_btn(Rectangle p, int *wait_idx, int *scroll_px)
{
	if (ui_button((Rectangle){p.x + p.width / 2.0f - 65, p.y + p.height - 42,
			130, 32}, "Back", false) == BTN_CLICKED)
	{
		*wait_idx = -1;
		*scroll_px = 0;
		return (true);
	}
	if (*wait_idx < 0 && IsKeyPressed(KEY_ESCAPE))
	{
		*scroll_px = 0;
		return (true);
	}
	return (false);
}

bool	kb_handle_reset(Rectangle p, t_key_config *cfg, int *wait_idx)
{
	Rectangle	btn;

	btn = (Rectangle){p.x + p.width - 104, p.y + 10, 88, 28};
	if (ui_button(btn, "Reset", false) == BTN_CLICKED)
	{
		*wait_idx = -1;
		keybind_reset_defaults(cfg);
		return (true);
	}
	return (false);
}

int	kb_scroll(Rectangle panel, int scroll_px, int total_h, int list_h)
{
	int			max_scroll;
	Rectangle	zone;

	max_scroll = total_h - list_h;
	if (max_scroll < 0)
		max_scroll = 0;
	zone = (Rectangle){panel.x, panel.y + 48.0f,
		panel.width, panel.height - 96.0f};
	if (CheckCollisionPointRec(GetMousePosition(), zone))
		scroll_px -= (int)(GetMouseWheelMove() * 36.0f);
	if (scroll_px < 0)
		scroll_px = 0;
	if (scroll_px > max_scroll)
		scroll_px = max_scroll;
	return (scroll_px);
}

bool	ui_draw_keybinds(t_key_config *cfg)
{
	static int	scroll_px = 0;
	static int	wait_idx = -1;
	t_kb_view	v;
	Rectangle	p;
	int			cap;

	overlay();
	p = kb_panel_rect();
	kb_draw_header(p);
	if (kb_handle_reset(p, cfg, &wait_idx))
		return (false);
	v = kb_view_from_panel(p);
	scroll_px = kb_scroll(p, scroll_px, kb_total_h(), v.list_bot - v.list_top);
	cap = 0;
	if (wait_idx >= 0)
		cap = keybind_capture_step(cfg, &wait_idx);
	if (v.list_bot > v.list_top)
	{
		BeginScissorMode(v.list_x, v.list_top, v.list_w,
			v.list_bot - v.list_top);
		wait_idx = kb_draw_list(v, scroll_px, wait_idx, cfg);
		EndScissorMode();
	}
	kb_draw_scrollbar(v, v.list_bot - v.list_top, kb_total_h(), scroll_px);
	if (cap != 0)
		return (false);
	return (kb_close_btn(p, &wait_idx, &scroll_px));
}

Rectangle	kb_panel_rect(void)
{
	int	ph;

	ph = GetScreenHeight() - 80;
	if (ph > 720)
		ph = 720;
	if (ph < 340)
		ph = 340;
	return ((Rectangle){(GetScreenWidth() - 620) / 2.0f,
		(GetScreenHeight() - ph) / 2.0f, 620.0f, (float)ph});
}

t_kb_view	kb_view_from_panel(Rectangle p)
{
	return ((t_kb_view){(int)p.x + 14, (int)p.width - 28,
		(int)p.y + 52, (int)p.y + (int)p.height - 50});
}
