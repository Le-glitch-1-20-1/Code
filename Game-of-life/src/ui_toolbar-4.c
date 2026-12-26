/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_toolbar-4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 21:05:20 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 23:04:57 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static t_ui_action	toolbar_draw_actions(int *x, t_toolbar_geom g, t_toolbar_state st)
{
	t_ui_action	act;

	act = toolbar_sim(x, g.pad, g.bsz, st.running);
	if (act == UI_ACTION_NONE)
		act = toolbar_files(x, g.pad, g.bsz);
	if (act == UI_ACTION_NONE)
		act = toolbar_tools(x, g.pad, g.bsz);
	DrawLine(*x + 3, g.pad + 2, *x + 3, g.pad + g.bsz - 2, ui_c_border());
	*x += 12;
	if (act == UI_ACTION_NONE)
		act = toolbar_view(x, g.pad, g.bsz, st.theme_idx);
	DrawLine(*x + 3, g.pad + 2, *x + 3, g.pad + g.bsz - 2, ui_c_border());
	*x += 12;
	return (act);
}

t_ui_action	ui_draw_toolbar(bool running, float *speed, int theme_idx)
{
	int			sw;
	int			pad;
	int			bsz;
	int			x;
	t_ui_action	act;

	sw = GetScreenWidth();
	pad = 5;
	bsz = 40 - pad * 2;
	DrawRectangle(0, 0, sw, 40, ui_c_panel());
	DrawLine(0, 40, sw, 40, ui_c_border());
	x = pad + 8;
	act = toolbar_draw_actions(&x, (t_toolbar_geom){pad, bsz},
			(t_toolbar_state){running, theme_idx});
	toolbar_speed(&x, pad, bsz, speed);
	if (act == UI_ACTION_NONE && icon_button((Rectangle){sw - bsz - pad - 8,
			pad, bsz, bsz}, icon_menu, "Menu", false) == BTN_CLICKED)
		act = UI_ACTION_MENU;
	return (act);
}
