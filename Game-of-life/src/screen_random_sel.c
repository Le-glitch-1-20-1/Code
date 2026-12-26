/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   screen_random_sel.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:31:05 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:31:24 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	draw_screen_random_sel(t_app *app)
{
	t_rect	r;
	int		alive;

	get_rand_bounds(app, &r);
	draw_rand_rect(r, app->cam);
	alive = (int)((r.xb - r.xa + 1) * (r.yb - r.ya + 1)
			* app->rand_state.density);
	draw_selection_info_box((t_sel_box){"Random", r.xa, r.ya,
		r.xb, r.yb, alive});
}
