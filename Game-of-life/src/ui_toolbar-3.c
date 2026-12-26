/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_toolbar-3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 21:05:20 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 20:03:30 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static float	slider_clamp01(float t)
{
	if (t < 0.0f)
		return (0.0f);
	if (t > 1.0f)
		return (1.0f);
	return (t);
}

static void	slider_handle_input(int x, int pad, int bsz, float *speed)
{
	Rectangle	hit;
	float		t;

	hit = (Rectangle){(float)(x - 6), (float)pad, 122.0f, (float)bsz};
	if (CheckCollisionPointRec(GetMousePosition(), hit)
		&& IsMouseButtonDown(MOUSE_BUTTON_LEFT))
	{
		t = slider_clamp01((GetMousePosition().x - x) / 110.0f);
		*speed = 1.0f + t * 119.0f;
	}
}

static void	toolbar_speed_slider(int *x, int pad, int bsz, float *speed)
{
	int		ty;
	int		pos;
	float	t;

	ty = pad + bsz / 2 - 2;
	DrawRectangle(*x, ty, 110, 4, ui_c_border());
	t = slider_clamp01((*speed - 1.0f) / 119.0f);
	pos = (int)(110 * t);
	DrawRectangle(*x, ty, pos, 4, ui_c_hi());
	DrawCircle(*x + pos, ty + 2, 5, ui_c_hi());
	slider_handle_input(*x, pad, bsz, speed);
	*x += 138;
}

static void	toolbar_speed(int *x, int pad, int bsz, float *speed)
{
	char	buf[8];

	DrawText("SPD", *x, pad + (bsz - FS) / 2, FS, ui_c_dim());
	*x += MeasureText("SPD", FS) + 6;
	toolbar_speed_slider(x, pad, bsz, speed);
	snprintf(buf, sizeof(buf), "%.0f", *speed);
	DrawText(buf, *x - 22, pad + (bsz - FS) / 2, FS, ui_c_hi());
}

t_ui_action	toolbar_center_btn(int *x, int pad, int bsz)
{
	Rectangle	rb;
	Vector2		m2;
	bool		hov2;
	bool		click2;

	rb = (Rectangle){(float)*x, (float)pad, (float)bsz, (float)bsz};
	m2 = GetMousePosition();
	hov2 = CheckCollisionPointRec(m2, rb);
	click2 = hov2 && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
	if (hov2 && IsMouseButtonDown(0))
		DrawRectangleRec(rb, ui_c_active());
	else if (hov2)
		DrawRectangleRec(rb, ui_c_hover());
	else
		DrawRectangleRec(rb, ui_c_panel());
	if (hov2)
		DrawRectangleLinesEx(rb, 1.0f, ui_c_hi());
	else
		DrawRectangleLinesEx(rb, 1.0f, ui_c_border());
	toolbar_center_crosshair(rb, hov2);
	*x += bsz + pad;
	if (click2)
		return (UI_ACTION_CENTER);
	return (UI_ACTION_NONE);
}
