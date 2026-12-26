/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   icon_btn.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:08:17 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 18:10:18 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	icon_btn_draw(Rectangle rect, t_icon_draw draw_fn,
				bool hov, bool active)
{
	Color	bg;

	if (active || (hov && IsMouseButtonDown(MOUSE_BUTTON_LEFT)))
		bg = ui_c_active();
	else if (hov)
		bg = ui_c_hover();
	else
		bg = ui_c_panel();
	DrawRectangleRec(rect, bg);
	DrawRectangleLinesEx(rect, 1.0f, icon_get_border(hov, active));
	if (hov && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
		DrawRectangleLinesEx((Rectangle){rect.x + 1.5f, rect.y + 1.5f,
			rect.width - 3.0f, rect.height - 3.0f}, 1.0f, ui_c_hi());
	draw_fn(rect.x + rect.width / 2.0f,
		rect.y + rect.height / 2.0f,
		icon_get_radius(rect), icon_get_color(hov, active));
}

static float	icon_get_radius(Rectangle rect)
{
	if (rect.width < rect.height)
		return (rect.width * 0.35f);
	return (rect.height * 0.35f);
}

static Color	icon_get_color(bool hov, bool active)
{
	if (hov || active)
		return (ui_c_hi());
	return (ui_c_text());
}

static Color	icon_get_border(bool hov, bool active)
{
	if (hov || active)
		return (ui_c_hi());
	return (ui_c_border());
}

t_btn_state	icon_button(Rectangle rect, t_icon_draw draw_fn,
				const char *tooltip, bool active)
{
	bool	hov;
	bool	click;

	hov = CheckCollisionPointRec(GetMousePosition(), rect);
	click = hov && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
	icon_btn_draw(rect, draw_fn, hov, active);
	if (hov && tooltip)
		draw_tooltip(rect, tooltip);
	if (click)
		return (BTN_CLICKED);
	if (hov)
		return (BTN_HOVERED);
	return (BTN_IDLE);
}
