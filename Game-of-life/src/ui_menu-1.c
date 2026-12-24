/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_menu-1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 23:17:24 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/24 22:20:54 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ui.h"

void	menu_init_items(t_menu_item *items)
{
	items[0].l = "Resume";
	items[0].a = MENU_RESUME;
	items[1].l = "Keybinds";
	items[1].a = MENU_KEYBINDS;
	items[2].l = "Credits";
	items[2].a = MENU_CREDITS;
	items[3].l = "Quit";
	items[3].a = MENU_QUIT;
}

void	credits_init(t_credit_line *lines)
{
	lines[0].l = "Game";
	lines[0].v = "Conway's Game of Life";
	lines[0].c = ui_c_text();
	lines[1].l = "Author";
	lines[1].v = "Le-glitch";
	lines[1].c = ui_c_accent2();
	lines[2].l = "Engine";
	lines[2].v = "raylib 5.0";
	lines[2].c = ui_c_hi();
	lines[3].l = "Language";
	lines[3].v = "C23 latest";
	lines[3].c = ui_c_text();
	lines[4].l = "Grid";
	lines[4].v = "Infinite (16x16 chunks)";
	lines[4].c = ui_c_text();
	lines[5].l = "Saves";
	lines[5].v = "Golly-compatible RLE format";
	lines[5].c = ui_c_text();
}

void	credits_draw_lines(t_credit_line *lines, int n, Rectangle p, int pw)
{
	int	i;
	int	y;
	int	vw;

	i = 0;
	while (i < n)
	{
		y = (int)p.y + 70 + i * 26;
		DrawText(lines[i].l, (int)p.x + 26, y, FS, ui_c_dim());
		vw = MeasureText(lines[i].v, FS);
		DrawText(lines[i].v, (int)p.x + pw - 26 - vw, y, FS, lines[i].c);
		i++;
	}
}

t_menu_action	menu_draw_panel(t_menu_item *items, Rectangle p, int pw,
					int ph)
{
	t_menu_action	act;
	float			bw;
	float			bh2;
	float			gap;
	int				i;

	text_c("MENU", FXL, (Vector2){p.x + pw / 2, p.y + 36}, ui_c_hi());
	DrawLine((int)p.x + 10, (int)p.y + 62,
		(int)p.x + pw - 10, (int)p.y + 62, ui_c_border());
	act = MENU_NONE;
	bw = pw - 50;
	bh2 = 42;
	gap = 10;
	i = 0;
	while (i < 4)
	{
		if (ui_button((Rectangle){p.x + 25, p.y + 78 + i * (bh2 + gap),
				bw, bh2}, items[i].l, false) == BTN_CLICKED)
			act = items[i].a;
		i++;
	}
	(void)ph;
	return (act);
}

t_menu_action	ui_draw_menu(void)
{
	t_menu_item		items[4];
	t_menu_action	act;
	Rectangle		p;
	int				pw;
	int				ph;

	overlay();
	pw = 340;
	ph = 290;
	p = (Rectangle){(GetScreenWidth() - pw) / 2.0f,
		(GetScreenHeight() - ph) / 2.0f, pw, ph};
	panel_draw(p, ui_c_panel(), ui_c_hi());
	menu_init_items(items);
	act = menu_draw_panel(items, p, pw, ph);
	if (IsKeyPressed(KEY_ESCAPE))
		act = MENU_RESUME;
	return (act);
}
