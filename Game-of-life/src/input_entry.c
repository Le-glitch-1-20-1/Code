/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_entry.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 16:53:41 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 16:54:20 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	handle_game_input(t_app *app)
{
	t_key_config	*k;
	Vector2			mouse;
	bool			ctrl;
	bool			on_ui;

	k = &app->keys;
	handle_game_zoom_pan(app, &mouse, &on_ui);
	handle_drawing(app, mouse, on_ui);
	if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)
		&& !IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
		app->drawing = false;
	ctrl = is_modifier_active(k->mod_save);
	if (handle_escape(app, ctrl))
		return ;
	if (!ctrl)
	{
		handle_no_ctrl(app);
		handle_speed(app);
	}
	else
		handle_ctrl_shortcuts(app);
	handle_clear_select(app, mouse, on_ui);
	handle_copy_select(app, mouse, on_ui);
}

void	apply_random_fill(t_chunk_map *map, const t_random_state *rs)
{
	int	x;
	int	y;

	y = rs->y0;
	while (y <= rs->y1)
	{
		x = rs->x0;
		while (x <= rs->x1)
		{
			if ((float)rand() / (float)RAND_MAX < rs->density)
				set_cell_global(map, x, y, 1);
			x++;
		}
		y++;
	}
}
