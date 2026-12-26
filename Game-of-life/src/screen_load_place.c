/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   screen_load_place.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:33:59 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:35:49 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	handle_load_chosen(t_app *app, const char *out_path)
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

static void	draw_screen_place_rotate(t_app *app)
{
	t_chunk_map	rotated;

	rotate_map_90(&app->place_map, &rotated);
	map_free(&app->place_map);
	app->place_map = rotated;
	center_map(&app->place_map);
	app->place_state.rotation = (app->place_state.rotation + 1) % 4;
}

static void	draw_place_info(t_app *app, int gx, int gy)
{
	t_bbox	box;

	map_bounding_box(&app->place_map, &box);
	draw_selection_info_box((t_sel_box){"Pattern", gx + box.x0, gy + box.y0,
		gx + box.x1, gy + box.y1, map_alive_count(&app->place_map)});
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

void	handle_place_drop(t_app *app, Vector2 mpos, int gx, int gy)
{
	if (!app->mid_panning && mpos.y <= GetScreenHeight() - 100
		&& IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
	{
		push_undo(app);
		stamp_pattern(app, gx, gy);
		map_free(&app->place_map);
		app->place_loaded = false;
		app->screen = SCREEN_GAME;
	}
	if (IsKeyPressed(KEY_ESCAPE))
	{
		map_free(&app->place_map);
		app->place_loaded = false;
		app->screen = SCREEN_GAME;
	}
}
