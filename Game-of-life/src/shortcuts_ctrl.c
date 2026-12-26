/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shortcuts_ctrl.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 16:45:23 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 16:47:38 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	handle_ctrl_undo_copy(t_app *app)
{
	t_key_config	*k;

	k = &app->keys;
	if (IsKeyPressed(k->undo))
	{
		app->running = false;
		pop_undo(app);
	}
	if (IsKeyPressed(k->copy))
	{
		app->running = false;
		app->copy_select_mode = true;
		app->copy_select_drag = false;
		app->clear_select_mode = false;
		app->paste_mode = false;
	}
}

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

void	ctrl_paste(t_app *app)
{
	if (!app->clipboard_valid)
		return ;
	if (app->place_loaded)
		map_free(&app->place_map);
	map_init(&app->place_map);
	map_copy(&app->place_map, &app->clipboard);
	center_map(&app->place_map);
	app->place_state = (t_place_state){0};
	app->place_loaded = true;
	app->copy_select_mode = false;
	app->clear_select_mode = false;
	app->paste_mode = false;
	app->was_running = app->running;
	app->running = false;
	app->screen = SCREEN_PLACE;
}

void	handle_ctrl_shortcuts(t_app *app)
{
	t_key_config	*k;

	k = &app->keys;
	handle_ctrl_undo_copy(app);
	if (IsKeyPressed(k->paste))
		ctrl_paste(app);
	if (IsKeyPressed(k->clear_zone))
	{
		app->running = false;
		app->clear_select_mode = true;
		app->clear_select_drag = false;
		app->copy_select_mode = false;
		app->paste_mode = false;
	}
}