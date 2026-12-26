/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 12:14:42 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 12:14:45 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	chunk_set(t_chunk *c, int x, int y, int v)
{
	if (v)
	{
		if (!chunk_get(c, x, y))
		{
			c->cells[y] |= (1u << x);
			c->alive_count++;
		}
	}
	else
	{
		if (chunk_get(c, x, y))
		{
			c->cells[y] &= ~(1u << x);
			c->alive_count--;
		}
	}
}

int	chunk_get(const t_chunk *c, int x, int y)
{
	return ((c->cells[y] >> x) & 1);
}

int	chunk_is_dead(const t_chunk *c)
{
	return (c->alive_count == 0);
}
