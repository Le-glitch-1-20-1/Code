/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kb_panel-2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 19:05:26 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 19:10:33 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	kb_draw_list_clipped(t_kb_view v, int scroll_px, int *wait_idx,
	t_key_config *cfg)
{
	if (v.list_bot <= v.list_top)
		return ;
	BeginScissorMode(v.list_x, v.list_top, v.list_w,
		v.list_bot - v.list_top);
	*wait_idx = kb_draw_list(v, scroll_px, *wait_idx, cfg);
	EndScissorMode();
}

static int	kb_capture_if_waiting(t_key_config *cfg, int *wait_idx)
{
	if (*wait_idx >= 0)
		return (keybind_capture_step(cfg, wait_idx));
	return (0);
}

static Rectangle	kb_panel_rect(void)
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

static t_kb_view	kb_view_from_panel(Rectangle p)
{
	return ((t_kb_view){(int)p.x + 14, (int)p.width - 28,
		(int)p.y + 52, (int)p.y + (int)p.height - 50});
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
	cap = kb_capture_if_waiting(cfg, &wait_idx);
	kb_draw_list_clipped(v, scroll_px, &wait_idx, cfg);
	kb_draw_scrollbar(v, v.list_bot - v.list_top, kb_total_h(), scroll_px);
	if (cap != 0)
		return (false);
	return (kb_close_btn(p, &wait_idx, &scroll_px));
}
