/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shortcuts_game.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 16:51:35 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 23:13:02 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	handle_speed(t_app *app)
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

static void	handle_game_zoom_pan(t_app *app, Vector2 *mouse, bool *on_ui)
{
	float	wheel;

	wheel = GetMouseWheelMove();
	if (wheel != 0.0f)
		apply_zoom(app, wheel);
	handle_pan(app);
	*mouse = GetMousePosition();
	*on_ui = (mouse->y <= 42) || (mouse->y > GetScreenHeight() - 28);
}

static void	handle_no_ctrl_misc(t_app *app)
{
	t_key_config	*k;

	k = &app->keys;
	if (IsKeyPressed(k->random))
		handle_key_random(app);
	if (IsKeyPressed(k->save))
		handle_key_save(app);
	if (IsKeyPressed(k->load))
	{
		app->was_running = app->running;
		app->running = false;
		app->screen = SCREEN_LOAD;
	}
}

void	handle_no_ctrl(t_app *app)
{
	handle_no_ctrl_keys(app);
	handle_no_ctrl_clear(app);
	handle_no_ctrl_center(app);
	handle_no_ctrl_misc(app);
}

static void	handle_no_ctrl_keys(t_app *app)
{
	t_key_config	*k;

	k = &app->keys;
	if (IsKeyPressed(k->toggle_play))
		app->running = !app->running;
	if (IsKeyPressed(k->step_once) && !app->running)
	{
		simulation_step(&app->map);
		app->generation++;
	}
	if (IsKeyPressed(k->toggle_grid))
		app->show_grid = !app->show_grid;
	if (IsKeyPressed(k->toggle_hud))
		app->show_hud = !app->show_hud;
	if (IsKeyPressed(k->toggle_chunk_debug))
		app->show_chunk_debug = !app->show_chunk_debug;
	if (IsKeyPressed(k->next_theme))
		app->theme_idx = (app->theme_idx + 1) % THEME_COUNT;
}
