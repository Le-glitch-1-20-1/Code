/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_coords.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 12:30:12 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 22:41:44 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static int	floor_mod(int a, int b)
{
	return (a - floor_div(a, b) * b);
}

static int	floor_div(int a, int b)
{
	return (a / b - (a % b != 0 && (a ^ b) < 0));
}

void	set_cell_global(t_chunk_map *m, int x, int y, int v)
{
	t_chunk	*c;
	int		cx;
	int		cy;

	cx = floor_div(x, CHUNK_SIZE);
	cy = floor_div(y, CHUNK_SIZE);
	if (v)
	{
		c = map_get_or_create(m, cx, cy);
		if (c)
			chunk_set(c, floor_mod(x, CHUNK_SIZE), floor_mod(y, CHUNK_SIZE), 1);
	}
	else
	{
		c = map_get(m, cx, cy);
		if (c)
			chunk_set(c, floor_mod(x, CHUNK_SIZE), floor_mod(y, CHUNK_SIZE), 0);
	}
}

int	get_cell_global(const t_chunk_map *m, int x, int y)
{
	t_chunk	*c;
	int		cx;
	int		cy;

	cx = floor_div(x, CHUNK_SIZE);
	cy = floor_div(y, CHUNK_SIZE);
	c = map_get(m, cx, cy);
	if (!c)
		return (0);
	return (chunk_get(c, floor_mod(x, CHUNK_SIZE), floor_mod(y, CHUNK_SIZE)));
}
