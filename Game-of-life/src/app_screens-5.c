/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app_screens-5.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 07:05:42 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/24 22:23:53 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "app.h"

void	handle_load_chosen(t_app *app, const char *out_path)
{
	map_init(&app->place_map);
	if (load_rle(out_path, &app->place_map, 0, 0) == 0)
	{
		center_map(&app->place_map);
		app->place_state = (t_place_state){0};
		app->place_loaded = true;
		app->screen = SCREEN_PLACE;
	}
	else
	{
		map_free(&app->place_map);
		app->running = false;
		app->screen = SCREEN_GAME;
	}
}

void	draw_screen_load(t_app *app)
{
	char	out_path[256];
	bool	chosen;
	bool	cancelled;

	out_path[0] = 0;
	cancelled = false;
	chosen = ui_draw_load_browser(out_path, sizeof(out_path), &cancelled);
	if (chosen)
		handle_load_chosen(app, out_path);
	else if (cancelled || IsKeyPressed(KEY_ESCAPE))
	{
		app->running = false;
		app->screen = SCREEN_GAME;
	}
}

void	draw_frame_menu(t_app *app)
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

void	draw_frame_screens(t_app *app)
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
