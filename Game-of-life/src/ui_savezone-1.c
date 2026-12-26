/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_savezone-1.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 23:06:43 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 19:20:07 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	sz_swap_coords(t_save_zone_state *sz)
{
	int	t;

	if (sz->x0 > sz->x1)
	{
		t = sz->x0;
		sz->x0 = sz->x1;
		sz->x1 = t;
	}
	if (sz->y0 > sz->y1)
	{
		t = sz->y0;
		sz->y0 = sz->y1;
		sz->y1 = t;
	}
	if (sz->x1 - sz->x0 + 1 > 0 && sz->y1 - sz->y0 + 1 > 0)
		sz->phase = 1;
}

static void	sz_screen_to_world(Vector2 m, t_camera2d_gol cam, int *x, int *y)
{
	*x = (int)floorf((m.x - cam.offset.x) / cam.zoom);
	*y = (int)floorf((m.y - cam.offset.y) / cam.zoom);
}

static void	sz_update_drag(t_save_zone_state *sz, Vector2 m, t_camera2d_gol cam,
	bool on_ui)
{
	if (!on_ui && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
	{
		sz->dragging = true;
		sz_screen_to_world(m, cam, &sz->x0, &sz->y0);
		sz->x1 = sz->x0;
		sz->y1 = sz->y0;
	}
	if (sz->dragging && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
		sz_screen_to_world(m, cam, &sz->x1, &sz->y1);
}

static void	sz_draw_empty(void)
{
	DrawRectangle(10, 50, 240, 50, (Color){14, 14, 22, 210});
	DrawRectangleLinesEx((Rectangle){10, 50, 240, 50}, 1.5f,
		(Color){127, 119, 221, 180});
	DrawText("RLE Export: 0 x 0", 18, 58, 15,
		(Color){200, 200, 255, 240});
	DrawText("Cells: 0", 18, 78, 15, (Color){200, 200, 255, 240});
}

void	sz_phase0_input(t_save_zone_state *sz, t_camera2d_gol cam)
{
	Vector2	m;
	bool	on_ui;

	m = GetMousePosition();
	on_ui = (m.y < 40.0f);
	if (sz->dragging && (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)
			|| IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE)))
	{
		sz->dragging = false;
		return ;
	}
	sz_update_drag(sz, m, cam, on_ui);
	if (sz->dragging && IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
	{
		sz->dragging = false;
		sz_swap_coords(sz);
	}
}
