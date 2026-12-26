/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kb_panel-1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:57:00 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 18:58:48 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static int	kb_total_h(void)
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

static void	kb_draw_header(Rectangle p)
{
	panel_draw(p, ui_c_panel(), ui_c_hi());
	DrawText("KEYBIND SETTINGS", (int)p.x + 18, (int)p.y + 15, FM, ui_c_hi());
	DrawLine((int)p.x + 10, (int)p.y + 44, (int)p.x + (int)p.width - 10,
		(int)p.y + 44, ui_c_border());
}

static bool	kb_close_btn(Rectangle p, int *wait_idx, int *scroll_px)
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

static bool	kb_handle_reset(Rectangle p, t_key_config *cfg, int *wait_idx)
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
