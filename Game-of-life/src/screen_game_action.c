/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   screen_game_action.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:28:01 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:28:18 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	handle_toolbar_action(t_app *app, t_ui_action act)
{
	handle_toolbar_act1(app, act);
	handle_toolbar_act2(app, act);
}
