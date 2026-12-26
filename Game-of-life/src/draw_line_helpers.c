/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_line_helpers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 15:05:36 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 15:06:00 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	bresenham_sx(int x0, int x1)
{
	if (x0 < x1)
		return (1);
	return (-1);
}

int	bresenham_sy(int y0, int y1)
{
	if (y0 < y1)
		return (1);
	return (-1);
}
