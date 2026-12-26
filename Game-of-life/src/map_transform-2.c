/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_transform-2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 13:14:34 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 13:14:54 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	rotate_map_90(const t_chunk_map *src, t_chunk_map *dst)
{
	t_chunk	*n;
	int		bi;

	map_init(dst);
	bi = 0;
	n = map_first((t_chunk_map *)src, &bi);
	while (n)
	{
		rotate_chunk(dst, n);
		n = map_next((t_chunk_map *)src, &bi, n);
	}
}
