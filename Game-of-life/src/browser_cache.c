/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   browser_cache.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:41:08 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 18:41:27 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	draw_rle_preview(const char *path, Rectangle dest)
{
	static char			cached_path[256] = "";
	static t_chunk_map	cached_map;
	static bool			cache_valid = false;

	if (strncmp(path, cached_path, sizeof(cached_path) - 1) != 0)
	{
		if (cache_valid)
			map_free(&cached_map);
		strncpy(cached_path, path, sizeof(cached_path) - 1);
		cached_path[sizeof(cached_path) - 1] = '\0';
		map_init(&cached_map);
		cache_valid = load_preview_cache(path, &cached_map);
	}
	if (!cache_valid)
	{
		text_c("empty", FS - 2, (Vector2){dest.x + dest.width / 2,
			dest.y + dest.height / 2}, ui_c_dim());
		return ;
	}
	draw_rle_preview_valid(&cached_map, dest);
}
