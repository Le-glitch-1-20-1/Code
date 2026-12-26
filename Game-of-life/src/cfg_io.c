/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cfg_io.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:00:01 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 23:12:41 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	save_key_config(const char *path, const t_key_config *cfg)
{
	FILE	*f;

	f = fopen(path, "w");
	if (!f)
		return ;
	fprintf(f,
		"pan_up=%d\npan_down=%d\npan_left=%d\npan_right=%d\n"
		"toggle_play=%d\nstep_once=%d\nclear=%d\nclear_zone=%d\n"
		"center_view=%d\nrandom=%d\nrotate=%d\ntoggle_grid=%d\n"
		"toggle_hud=%d\ntoggle_chunk_debug=%d\nnext_theme=%d\n"
		"undo=%d\ncopy=%d\npaste=%d\nspeed_up=%d\nspeed_down=%d\n"
		"mod_save=%d\nsave=%d\nload=%d\n",
		cfg->pan_up, cfg->pan_down, cfg->pan_left, cfg->pan_right,
		cfg->toggle_play, cfg->step_once, cfg->clear, cfg->clear_zone,
		cfg->center_view, cfg->random, cfg->rotate, cfg->toggle_grid,
		cfg->toggle_hud, cfg->toggle_chunk_debug, cfg->next_theme,
		cfg->undo, cfg->copy, cfg->paste, cfg->speed_up, cfg->speed_down,
		cfg->mod_save, cfg->save, cfg->load);
	fclose(f);
}

t_key_config	load_key_config(const char *path)
{
	t_key_config	cfg;
	FILE			*f;
	char			key[64];
	int				val;

	cfg = default_key_config();
	f = fopen(path, "r");
	if (!f)
		return (cfg);
	while (fscanf(f, " %63[^=]=%d", key, &val) == 2)
	{
		cfg_parse_line1(&cfg, key, val);
		cfg_parse_line2(&cfg, key, val);
	}
	fclose(f);
	return (cfg);
}

static void	cfg_parse_line1(t_key_config *cfg, char *key, int val)
{
	if (!strcmp(key, "pan_up"))
		cfg->pan_up = val;
	else if (!strcmp(key, "pan_down"))
		cfg->pan_down = val;
	else if (!strcmp(key, "pan_left"))
		cfg->pan_left = val;
	else if (!strcmp(key, "pan_right"))
		cfg->pan_right = val;
	else if (!strcmp(key, "toggle_play"))
		cfg->toggle_play = val;
	else if (!strcmp(key, "step_once"))
		cfg->step_once = val;
	else if (!strcmp(key, "clear"))
		cfg->clear = val;
	else if (!strcmp(key, "clear_zone"))
		cfg->clear_zone = val;
	else if (!strcmp(key, "center_view"))
		cfg->center_view = val;
	else if (!strcmp(key, "random"))
		cfg->random = val;
	else if (!strcmp(key, "rotate"))
		cfg->rotate = val;
}

static void	cfg_parse_line2(t_key_config *cfg, char *key, int val)
{
	if (!strcmp(key, "toggle_grid"))
		cfg->toggle_grid = val;
	else if (!strcmp(key, "toggle_hud"))
		cfg->toggle_hud = val;
	else if (!strcmp(key, "toggle_chunk_debug"))
		cfg->toggle_chunk_debug = val;
	else if (!strcmp(key, "next_theme"))
		cfg->next_theme = val;
	else if (!strcmp(key, "undo"))
		cfg->undo = val;
	else if (!strcmp(key, "copy"))
		cfg->copy = val;
	else if (!strcmp(key, "paste"))
		cfg->paste = val;
	else if (!strcmp(key, "speed_up"))
		cfg->speed_up = val;
	else if (!strcmp(key, "speed_down"))
		cfg->speed_down = val;
	else if (!strcmp(key, "mod_save"))
		cfg->mod_save = val;
	else if (!strcmp(key, "save"))
		cfg->save = val;
	else if (!strcmp(key, "load"))
		cfg->load = val;
}
