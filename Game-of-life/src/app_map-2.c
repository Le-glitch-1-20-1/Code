/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app_map-2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 07:23:22 by le-glitch         #+#    #+#             */
/*   Updated: 2026/06/27 12:00:00 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "app.h"

int	save_zone_rle(const char *path, const t_chunk_map *src, t_rect r)
{
	t_chunk_map	tmp;
	int			res;
	int			x;
	int			y;

	map_init(&tmp);
	y = r.ya;
	while (y <= r.yb)
	{
		x = r.xa;
		while (x <= r.xb)
		{
			if (get_cell_global(src, x, y))
				set_cell_global(&tmp, x - r.xa, y - r.ya, 1);
			x++;
		}
		y++;
	}
	res = save_rle(path, &tmp);
	map_free(&tmp);
	return (res);
}
