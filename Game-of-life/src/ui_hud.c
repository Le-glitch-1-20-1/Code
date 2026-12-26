/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_hud.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:02:29 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 18:07:05 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	hud_graph_loop(const int *pop, int start, int n, t_graph_geom g)
{
	int				i;
	int				v;
	int				bar_h;
	unsigned char	intensity;
	float			bw;

	if (g.pm <= 0 || n <= 0)
		return ;
	i = -1;
	while (++i < n)
	{
		v = pop[start + i];
		bar_h = (int)((float)v / g.pm * (g.gh - 2));
		if (bar_h < 1 && v > 0)
			bar_h = 1;
		intensity = (unsigned char)(100 + 120 * v / g.pm);
		bw = g.bar_w;
		if (g.bar_w > 1)
			bw = g.bar_w - 0.5f;
		DrawRectangleRec((Rectangle){g.gx + i * g.bar_w,
			g.gy + g.gh - 1 - bar_h, bw, (float)bar_h},
			(Color){intensity / 2, intensity / 3, intensity, 200});
	}
}

static void	hud_draw_graph_bars(int gw, t_hud_info h, t_graph_geom g)
{
	int	start;
	int	n;

	start = 0;
	if (h.pop_count > gw)
		start = h.pop_count - gw;
	n = h.pop_count - start;
	if (n <= 0)
		n = 1;
	g.bar_w = (float)gw / (float)n;
	hud_graph_loop(h.pop_history, start, n, g);
	DrawText("pop", g.gx + 2, g.gy + 1, 10, ui_c_dim());
}

static void	hud_draw_graph(int x, int by, int bh, t_hud_info h)
{
	int				gw;
	int				gh;
	int				sw;
	t_graph_geom	g;

	sw = GetScreenWidth();
	gw = 140;
	if (x + gw + 10 > sw)
		gw = sw - x - 10;
	if (gw < 40)
		return ;
	gh = bh - 6;
	DrawRectangle(x, by + 3, gw, gh, (Color){18, 18, 28, 200});
	DrawRectangleLinesEx((Rectangle){x, by + 3, gw, gh}, 1.0f, ui_c_border());
	g.gx = x;
	g.gy = by + 3;
	g.gh = gh;
	g.pm = h.pop_max;
	hud_draw_graph_bars(gw, h, g);
}

static void	hud_draw_status(bool running, int x, int y)
{
	if (running)
		DrawText("[RUN]", x, y, FS, ui_c_green());
	else
		DrawText("[PAU]", x, y, FS, ui_c_yellow());
}

void	hud_draw_text(t_hud_info h, int by)
{
	int		x;
	int		y;
	char	buf[64];

	x = 80;
	y = by + (26 - FS) / 2;
	snprintf(buf, sizeof(buf), "Gen:%d", h.generation);
	DrawText(buf, x, y, FS, ui_c_text());
	snprintf(buf, sizeof(buf), "%d cells", h.alive_count);
	DrawText(buf, x + 130, y, FS, ui_c_text());
	snprintf(buf, sizeof(buf), "%.0f g/s", h.speed);
	DrawText(buf, x + 280, y, FS, ui_c_hi());
	snprintf(buf, sizeof(buf), "%d FPS", GetFPS());
	DrawText(buf, x + 370, y, FS, ui_c_dim());
	snprintf(buf, sizeof(buf), "(%d, %d)", h.gx, h.gy);
	DrawText(buf, x + 460, y, FS, ui_c_dim());
}
