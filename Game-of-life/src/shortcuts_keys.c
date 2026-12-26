/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shortcuts_keys.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 16:47:57 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 16:51:15 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	handle_no_ctrl_clear(t_app *app)
{
	t_key_config	*k;

	k = &app->keys;
	if (!IsKeyPressed(k->clear))
		return ;
	push_undo(app);
	map_free(&app->map);
	map_init(&app->map);
	app->generation = 0;
	app->drawing = false;
	app->running = false;
	app->pop_count = 0;
	app->pop_max = 0;
}

static void	handle_no_ctrl_center(t_app *app)
{
	t_key_config	*k;

	k = &app->keys;
	if (IsKeyPressed(k->center_view))
	{
		app->cam.offset.x = GetScreenWidth() / 2.0f;
		app->cam.offset.y = GetScreenHeight() / 2.0f;
	}
}

int	handle_escape(t_app *app, bool ctrl)
{
	if (!IsKeyPressed(KEY_ESCAPE))
		return (0);
	if (app->clear_select_mode)
	{
		app->clear_select_mode = false;
		app->clear_select_drag = false;
		return (1);
	}
	if (app->copy_select_mode)
	{
		app->copy_select_mode = false;
		app->copy_select_drag = false;
		return (1);
	}
	if (!ctrl)
	{
		app->was_running = app->running;
		app->running = false;
		app->screen = SCREEN_MENU;
		app->menu_just_opened = true;
	}
	return (1);
}

void	handle_key_random(t_app *app)
{
	app->was_running = app->running;
	app->running = false;
	app->rand_state = (t_random_state){0};
	app->rand_state.density = 0.3f;
	app->screen = SCREEN_RANDOM;
}

void	handle_key_save(t_app *app)
{
	app->was_running = app->running;
	app->running = false;
	app->save_zone = (t_save_zone_state){0};
	snprintf(app->save_zone.name_buf,
		sizeof(app->save_zone.name_buf), "my_pattern");
	app->screen = SCREEN_SAVE_ZONE;
}
