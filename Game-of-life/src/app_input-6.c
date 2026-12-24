/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app_input-6.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 23:08:03 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/24 23:06:16 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "app.h"

static bool	is_modifier_active(int mod_key)
{
	if (IsKeyDown(mod_key))
		return (true);
	if (mod_key == KEY_LEFT_CONTROL || mod_key == KEY_RIGHT_CONTROL)
		return (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL));
	if (mod_key == KEY_LEFT_SHIFT || mod_key == KEY_RIGHT_SHIFT)
		return (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT));
	if (mod_key == KEY_LEFT_ALT || mod_key == KEY_RIGHT_ALT)
		return (IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT));
	if (mod_key == KEY_LEFT_SUPER || mod_key == KEY_RIGHT_SUPER)
		return (IsKeyDown(KEY_LEFT_SUPER) || IsKeyDown(KEY_RIGHT_SUPER));
	return (false);
}

void	handle_speed(t_app *app)
{
	t_key_config	*k;

	k = &app->keys;
	if (IsKeyDown(k->speed_up))
	{
		app->speed += 0.5f;
		if (app->speed > 120)
			app->speed = 120;
	}
	if (IsKeyDown(k->speed_down))
	{
		app->speed -= 0.5f;
		if (app->speed < 1)
			app->speed = 1;
	}
}

void	handle_game_zoom_pan(t_app *app, Vector2 *mouse, bool *on_ui)
{
	float	wheel;

	wheel = GetMouseWheelMove();
	if (wheel != 0.0f)
		apply_zoom(app, wheel);
	handle_pan(app);
	*mouse = GetMousePosition();
	*on_ui = (mouse->y <= 42) || (mouse->y > GetScreenHeight() - 28);
}

void	handle_game_input(t_app *app)
{
	t_key_config	*k;
	Vector2			mouse;
	bool			ctrl;
	bool			on_ui;

	k = &app->keys;
	handle_game_zoom_pan(app, &mouse, &on_ui);
	handle_drawing(app, mouse, on_ui);
	if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)
		&& !IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
		app->drawing = false;
	ctrl = is_modifier_active(k->mod_save);
	if (handle_escape(app, ctrl))
		return ;
	if (!ctrl)
	{
		handle_no_ctrl(app);
		handle_speed(app);
	}
	else
		handle_ctrl_shortcuts(app);
	handle_clear_select(app, mouse, on_ui);
	handle_copy_select(app, mouse, on_ui);
}
