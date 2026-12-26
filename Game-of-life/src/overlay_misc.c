/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   overlay_misc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:42:23 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:43:05 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	draw_selections(t_app *app)
{
	draw_selections_clear(app);
	draw_selections_copy(app);
}

void	draw_place_preview(t_app *app)
{
	t_prev_ctx	ctx;
	t_bbox		box;

	ctx.mouse = GetMousePosition();
	ctx.gx = (int)floorf((ctx.mouse.x - app->cam.offset.x) / app->cam.zoom);
	ctx.gy = (int)floorf((ctx.mouse.y - app->cam.offset.y) / app->cam.zoom);
	map_bounding_box(&app->place_map, &box);
	ctx.x0 = box.x0;
	ctx.y0 = box.y0;
	ctx.x1 = box.x1;
	ctx.y1 = box.y1;
	if (ctx.x0 > ctx.x1)
		return ;
	draw_place_preview_rect(app, (t_prev_rect){ctx.x0, ctx.y0,
		ctx.x1, ctx.y1, ctx.gx, ctx.gy});
	ctx.cs = app->cam.zoom - 1.0f;
	draw_place_preview_cells(app, ctx.gx, ctx.gy, ctx.cs);
}
