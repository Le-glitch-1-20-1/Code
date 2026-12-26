/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rand_overlay-2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 19:16:36 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 22:50:08 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	rand_draw_slider(t_random_state *rs, Rectangle p, int pw)
{
	t_slider_geom	sg;
	Rectangle		hit;

	sg.slx = (int)p.x + 90;
	sg.sly = (int)p.y + 88;
	sg.slw = pw - 140;
	rand_draw_slider_bar(rs, sg, p);
	hit = (Rectangle){(float)sg.slx, (float)(p.y + 74), (float)sg.slw, 24};
	rand_slider_input(rs, hit, sg.slx, sg.slw);
}

static void	rand_phase1_buttons(t_random_state *rs, Rectangle p, int pw, int ph)
{
	if (ui_button((Rectangle){p.x + 20, p.y + ph - 46, 140, 34},
		"Fill", false) == BTN_CLICKED)
		rs->confirmed = true;
	if (ui_button((Rectangle){p.x + pw - 160, p.y + ph - 46, 140, 34},
		"Cancel", false) == BTN_CLICKED || IsKeyPressed(KEY_ESCAPE))
		rs->cancelled = true;
}

static void	rand_phase1(t_random_state *rs, int sw, int sh)
{
	char		info[64];
	Rectangle	p;
	int			pw;
	int			ph;

	pw = 420;
	ph = 220;
	overlay();
	p = (Rectangle){(sw - pw) / 2.0f, (sh - ph) / 2.0f, pw, ph};
	panel_draw(p, ui_c_panel(), ui_c_hi());
	text_c("RANDOM FILL", FM, (Vector2){p.x + pw / 2,
		p.y + 26}, ui_c_hi());
	DrawLine((int)p.x + 10, (int)p.y + 44,
		(int)p.x + pw - 10, (int)p.y + 44, ui_c_border());
	snprintf(info, sizeof(info), "Region: %d x %d cells",
		rs->x1 - rs->x0 + 1, rs->y1 - rs->y0 + 1);
	DrawText(info, (int)p.x + 20, (int)p.y + 54, FS, ui_c_text());
	DrawText("Density:", (int)p.x + 20, (int)p.y + 82, FS, ui_c_dim());
	rand_draw_slider(rs, p, pw);
	rand_phase1_buttons(rs, p, pw, ph);
}

void	ui_draw_random_overlay(t_random_state *rs, t_camera2d_gol cam)
{
	if (rs->phase == 0)
		rand_phase0(rs, cam);
	else
		rand_phase1(rs, GetScreenWidth(), GetScreenHeight());
}
