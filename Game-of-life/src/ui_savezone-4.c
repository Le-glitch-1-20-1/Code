/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_savezone-4.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 21:05:20 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 19:27:10 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static t_bbox	sz_normalize_box(t_save_zone_state *sz)
{
	t_bbox	box;

	box = (t_bbox){sz->x0, sz->y0, sz->x1, sz->y1};
	if (box.x0 > box.x1)
	{
		box.x0 = sz->x1;
		box.x1 = sz->x0;
	}
	if (box.y0 > box.y1)
	{
		box.y0 = sz->y1;
		box.y1 = sz->y0;
	}
	return (box);
}

void	sz_phase0_draw(t_save_zone_state *sz, t_camera2d_gol cam)
{
	if (!sz->dragging)
	{
		sz_draw_empty();
		return ;
	}
	sz_draw_dragging(sz, cam);
}
