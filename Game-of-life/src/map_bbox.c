/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_bbox.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 12:35:22 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 12:36:37 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	bbox_update(const t_chunk *c, int lx, int ly, t_bbox *box)
{
	int	gx;
	int	gy;

	gx = c->cx * CHUNK_SIZE + lx;
	gy = c->cy * CHUNK_SIZE + ly;
	if (gx < box->x0)
		box->x0 = gx;
	if (gx > box->x1)
		box->x1 = gx;
	if (gy < box->y0)
		box->y0 = gy;
	if (gy > box->y1)
		box->y1 = gy;
}

static void	bbox_scan_chunk(const t_chunk *c, t_bbox *box)
{
	int	lx;
	int	ly;

	ly = 0;
	while (ly < CHUNK_SIZE)
	{
		if (c->cells[ly])
		{
			lx = 0;
			while (lx < CHUNK_SIZE)
			{
				if (chunk_get(c, lx, ly))
					bbox_update(c, lx, ly, box);
				lx++;
			}
		}
		ly++;
	}
}

void	map_bounding_box(const t_chunk_map *m, t_bbox *box)
{
	t_chunk	*node;
	int		bucket;

	box->x0 = 0x7FFFFFFF;
	box->y0 = 0x7FFFFFFF;
	box->x1 = -0x7FFFFFFF;
	box->y1 = -0x7FFFFFFF;
	node = map_first((t_chunk_map *)m, &bucket);
	while (node)
	{
		bbox_scan_chunk(node, box);
		node = map_next((t_chunk_map *)m, &bucket, node);
	}
	if (box->x0 == 0x7FFFFFFF)
		*box = (t_bbox){0, 0, 0, 0};
}
