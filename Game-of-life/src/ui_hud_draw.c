/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_hud_draw.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:07:21 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 18:07:39 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	ui_draw_hud(t_hud_info h)
{
	int	sw;
	int	sh;
	int	by;

	sw = GetScreenWidth();
	sh = GetScreenHeight();
	by = sh - 26;
	DrawRectangle(0, by, sw, 26, ui_c_panel());
	DrawLine(0, by, sw, by, ui_c_border());
	hud_draw_status(h.running, 10, by + (26 - FS) / 2);
	hud_draw_text(h, by);
	if (h.pop_count > 1 && h.pop_max > 0)
		hud_draw_graph(10 + 70 + 130 + 150 + 90 + 90 + 120, by, 26, h);
}
