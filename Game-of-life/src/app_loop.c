/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app_loop.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 11:54:00 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 23:00:29 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	draw_frame_menu(t_app *app)
{
	t_menu_action	mact;

	app->copy_select_mode = false;
	app->copy_select_drag = false;
	app->clear_select_mode = false;
	app->clear_select_drag = false;
	if (app->menu_just_opened)
	{
		app->menu_just_opened = false;
		return ;
	}
	mact = ui_draw_menu();
	if (mact == MENU_RESUME)
	{
		app->running = app->was_running;
		app->screen = SCREEN_GAME;
	}
	else if (mact == MENU_KEYBINDS)
		app->screen = SCREEN_KEYBINDS;
	else if (mact == MENU_CREDITS)
		app->screen = SCREEN_CREDITS;
	else if (mact == MENU_QUIT)
		app->should_quit = true;
}

static void	record_pop_history(t_app *app)
{
	int	alive;
	int	idx;

	alive = map_alive_count(&app->map);
	idx = app->pop_count % POP_HISTORY_LEN;
	app->pop_history[idx] = alive;
	app->pop_count++;
	if (alive > app->pop_max)
		app->pop_max = alive;
}

void	update(t_app *app, float dt)
{
	float	td;
	int		steps;

	if (app->screen != SCREEN_GAME)
		return ;
	handle_game_input(app);
	if (!app->running)
		return ;
	app->tick_acc += dt;
	td = 1.0f / app->speed;
	steps = 0;
	while (app->tick_acc >= td && steps < MAX_STEPS_FRAME)
	{
		simulation_step(&app->map);
		app->generation++;
		app->tick_acc -= td;
		steps++;
	}
	if (app->tick_acc > td)
		app->tick_acc = td;
	if (steps > 0)
		record_pop_history(app);
}

void	draw_frame(t_app *app)
{
	t_color_theme	th;
	t_renderer		opts;

	th = get_theme(app->theme_idx);
	BeginDrawing();
	ClearBackground(th.bg);
	opts.show_grid = app->show_grid;
	opts.show_chunk_debug = app->show_chunk_debug;
	opts.theme_idx = app->theme_idx;
	renderer_draw(&app->map, app->cam, &opts);
	draw_selections(app);
	draw_frame_screens(app);
	EndDrawing();
}

static void	draw_frame_screens(t_app *app)
{
	if (app->screen == SCREEN_GAME)
		draw_screen_game(app);
	else if (app->screen == SCREEN_RANDOM)
		draw_screen_random(app);
	else if (app->screen == SCREEN_SAVE_ZONE)
		draw_screen_save_zone(app);
	else if (app->screen == SCREEN_PLACE)
		draw_screen_place(app);
	else if (app->screen == SCREEN_MENU)
		draw_frame_menu(app);
	else if (app->screen == SCREEN_KEYBINDS)
	{
		if (ui_draw_keybinds(&app->keys))
			app->screen = SCREEN_MENU;
	}
	else if (app->screen == SCREEN_CREDITS)
	{
		if (ui_draw_credits() || IsKeyPressed(KEY_ESCAPE))
			app->screen = SCREEN_MENU;
	}
	else if (app->screen == SCREEN_LOAD)
		draw_screen_load(app);
	else if (app->screen == SCREEN_SAVE)
		app->screen = SCREEN_SAVE_ZONE;
}
