/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_button.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:56:23 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:56:43 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

t_btn_state	ui_button(Rectangle r, const char *label, bool active)
{
	Vector2	m;
	bool	hov;
	bool	click;

	m = GetMousePosition();
	hov = CheckCollisionPointRec(m, r);
	click = hov && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
	DrawRectangleRec(r, button_bg(hov, active));
	if (hov || active)
		DrawRectangleLinesEx(r, 1.0f, ui_c_hi());
	else
		DrawRectangleLinesEx(r, 1.0f, ui_c_border());
	if (hov || active)
		text_c(label, FS, (Vector2){r.x + r.width / 2,
			r.y + r.height / 2}, ui_c_hi());
	else
		text_c(label, FS, (Vector2){r.x + r.width / 2,
			r.y + r.height / 2}, ui_c_text());
	if (click)
		return (BTN_CLICKED);
	if (hov)
		return (BTN_HOVERED);
	return (BTN_IDLE);
}
