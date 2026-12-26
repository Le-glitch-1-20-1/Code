/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   screen_place.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:36:09 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:36:29 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	draw_screen_place(t_app *app)
{
	Vector2	mpos;
	int		gx;
	int		gy;
	float	wheel;

	draw_place_preview(app);
	handle_pan(app);
	if (IsKeyPressed(app->keys.toggle_grid))
		app->show_grid = !app->show_grid;
	ui_draw_toolbar(app->running, &app->speed, app->theme_idx);
	mpos = GetMousePosition();
	gx = (int)floorf((mpos.x - app->cam.offset.x) / app->cam.zoom);
	gy = (int)floorf((mpos.y - app->cam.offset.y) / app->cam.zoom);
	draw_place_info(app, gx, gy);
	wheel = GetMouseWheelMove();
	if (wheel != 0)
		apply_zoom(app, wheel);
	if (IsKeyPressed(app->keys.rotate))
		draw_screen_place_rotate(app);
	handle_place_drop(app, mpos, gx, gy);
}
