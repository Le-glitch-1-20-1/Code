/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_iter.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 12:28:33 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 12:29:53 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	map_remove_dead(t_chunk_map *m)
{
	t_chunk		**pp;
	t_chunk		*node;
	int			i;

	i = 0;
	while (i < MAP_SIZE)
	{
		pp = &m->buckets[i];
		while (*pp)
		{
			node = *pp;
			if (chunk_is_dead(node))
			{
				*pp = node->next;
				free(node);
				m->chunk_count--;
			}
			else
				pp = &node->next;
		}
		i++;
	}
}

int	map_alive_count(const t_chunk_map *m)
{
	t_chunk	*node;
	int		total;
	int		i;

	total = 0;
	i = 0;
	while (i < MAP_SIZE)
	{
		node = m->buckets[i];
		while (node)
		{
			total += node->alive_count;
			node = node->next;
		}
		i++;
	}
	return (total);
}

void	map_copy(t_chunk_map *dst, const t_chunk_map *src)
{
	t_chunk	*node;
	t_chunk	*dc;
	int		bucket;

	if (!dst || !src)
		return ;
	map_init(dst);
	node = map_first(src, &bucket);
	while (node)
	{
		dc = map_get_or_create(dst, node->cx, node->cy);
		if (dc)
		{
			*dc = *node;
			dc->next = NULL;
		}
		node = map_next(src, &bucket, node);
	}
}

t_chunk	*map_first(const t_chunk_map *m, int *bucket_idx)
{
	int	i;

	i = 0;
	while (i < MAP_SIZE)
	{
		if (m->buckets[i])
		{
			*bucket_idx = i;
			return (m->buckets[i]);
		}
		i++;
	}
	*bucket_idx = MAP_SIZE;
	return (NULL);
}

t_chunk	*map_next(const t_chunk_map *m, int *bucket_idx, t_chunk *current)
{
	int	i;

	if (current->next)
		return (current->next);
	i = *bucket_idx + 1;
	while (i < MAP_SIZE)
	{
		if (m->buckets[i])
		{
			*bucket_idx = i;
			return (m->buckets[i]);
		}
		i++;
	}
	*bucket_idx = MAP_SIZE;
	return (NULL);
}
