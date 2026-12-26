/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   themes-1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:18:52 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:22:11 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	theme_violet(t_color_theme *t)
{
	t->name = "Violet";
	t->bg = (Color){14, 18, 20, 255};
	t->cell = (Color){127, 119, 221, 255};
	t->grid = (Color){35, 35, 40, 255};
}

static void	theme_vert(t_color_theme *t)
{
	t->name = "Vert";
	t->bg = (Color){10, 18, 14, 255};
	t->cell = (Color){72, 200, 120, 255};
	t->grid = (Color){25, 40, 30, 255};
}

static void	theme_ambre(t_color_theme *t)
{
	t->name = "Ambre";
	t->bg = (Color){18, 14, 8, 255};
	t->cell = (Color){230, 160, 40, 255};
	t->grid = (Color){40, 35, 20, 255};
}

static void	theme_cyan(t_color_theme *t)
{
	t->name = "Cyan";
	t->bg = (Color){8, 16, 20, 255};
	t->cell = (Color){60, 200, 210, 255};
	t->grid = (Color){20, 35, 42, 255};
}

t_color_theme	get_theme(int idx)
{
	t_color_theme	t;

	if (idx == 0)
		theme_violet(&t);
	else if (idx == 1)
		theme_vert(&t);
	else if (idx == 2)
		theme_ambre(&t);
	else if (idx == 3)
		theme_cyan(&t);
	else
		theme_blanc(&t);
	return (t);
}
